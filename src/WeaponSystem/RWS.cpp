#include "RWS.h"
#include <random>
#include <string>
#include <iostream>
#include "Ammo.h"
#include "logger.h"
#include "FCS.h"
#include "ShootingModel.h"

void RWS::SetId(int id)
{
	this->id = id;
}

void RWS::SetName(std::string name)
{
	this->name = name;
}

double const& RWS::GetId() const
{
	return id;
}

std::string const& RWS::GetName() const
{
	return name;
}

void RWSRotationParameters::SetTurretHorizontalRotationSpeed(double horizontalRotationSpeed)
{
	this->horizontalRotationSpeed = horizontalRotationSpeed;
}

void RWSRotationParameters::SetTurretElevationRotationSpeed(double elevationRotationSpeed)
{
	this->elevationRotationSpeed = elevationRotationSpeed;
}

void RWSRotationParameters::SetTurretMinElevationAngle(double minElevationAngle)
{
	this->minElevationAngle = minElevationAngle;
}

void RWSRotationParameters::SetTurretMaxElevationAngle(double maxElevationAngle)
{
	this->maxElevationAngle = maxElevationAngle;
}

void RWSRotationParameters::SetTurretMinHorizontalAngle(double minHorizontalAngle)
{
	this->minHorizontalAngle = minHorizontalAngle;
}

void RWSRotationParameters::SetTurretMaxHorizontalAngle(double maxHorizontalAngle)
{
	this->maxHorizontalAngle = maxHorizontalAngle;
}

double const& RWSRotationParameters::GetTurretHorizontalRotationSpeed() const
{
	return horizontalRotationSpeed;
}

double const& RWSRotationParameters::GetTurretElevationRotationSpeed() const
{
	return elevationRotationSpeed;
}

double const& RWSRotationParameters::GetTurretMinElevationAngle() const
{
	return minElevationAngle;
}

double const& RWSRotationParameters::GetTurretMaxElevationAngle() const
{
	return maxElevationAngle;
}

double const& RWSRotationParameters::GetTurretMinHorizontalAngle() const
{
	return minHorizontalAngle;
}

double const& RWSRotationParameters::GetTurretMaxHorizontalAngle() const
{
	return maxHorizontalAngle;
}

void RWSCurrentPosition::SetTurretCurrentHorizontalAngle(double currentHorizontalAngle)
{
	this->turretCurrentHorizontalAngle = currentHorizontalAngle;
}

void RWSCurrentPosition::SetTurretCurrentElevationAngle(double currentElevationAngle)
{
	this->turretCurrentElevationAngle = currentElevationAngle;
}

double RWSCurrentPosition::GetTurretCurrentHorizontalAngle()
{
	return turretCurrentHorizontalAngle;
}

double RWSCurrentPosition::GetTurretCurrentElevationAngle()
{
	return turretCurrentElevationAngle;
}

void LeadPointPositionForRWS::SetHorizontalAngleToLeadPoint(double horizontalAngleToLeadPoint)
{
	this->horizontalAngleToLeadPoint = horizontalAngleToLeadPoint;
}

void LeadPointPositionForRWS::SetElevationAngleToLeadPoint(double elevationAngleToLeadPoint)
{
	this->elevationAngleToLeadPoint = elevationAngleToLeadPoint;
}

double LeadPointPositionForRWS::GetHorizontalAngleToLeadPoint()
{
	return horizontalAngleToLeadPoint;
}

double LeadPointPositionForRWS::GetElevationAngleToLeadPoint()
{
	return elevationAngleToLeadPoint;
}

glm::dvec2 RWS::FindVerticalOffsetFromDistance(double& distanceOfTarget, double sightAccuracy, std::map <double, double> estimatedIncidenceAngle)
{
	Logger::writeLog("RWS::FindVertivalOffsetFromDistance is running", spdlog::level::info);
	if (sightAccuracy < 0)
	{
		Logger::writeLog("Error. Sight Accuracy < 0", spdlog::level::err);
		throw std::logic_error("Error. Sight Accuracy < 0");
	}

	if (distanceOfTarget < 0)
	{
		Logger::writeLog("Error. Distance to target < 0", spdlog::level::err);
		throw std::logic_error("Error. Distance to target < 0");
	}

	// Нет погрешности
	if (sightAccuracy == 0)
	{
		sigmaY = 0;
		Logger::writeLog("Sight Accuracy is 0, no vertical offset", spdlog::level::err);
		return glm::dvec2(0, 0);
	}

	if (distance.empty())
	{
		for (auto iterator = estimatedIncidenceAngle.begin(); iterator != estimatedIncidenceAngle.end(); iterator++)
		{
			distance.push_back(iterator->first);
			incidenceAngle.push_back(iterator->second);
		}
	}

	else
	{
		for (auto iterator = estimatedIncidenceAngle.begin(); iterator != estimatedIncidenceAngle.end(); iterator++)
		{
			size_t index = std::distance(estimatedIncidenceAngle.begin(), iterator);
			distance[index] = iterator->first;
			incidenceAngle[index] = iterator->second;
		}
	}

	// Определяем, насколько ошибся прицел-дальномер: определил дистанцию ближе на -sightAccuracy/2 или дальше на sightAccuracy/2 
	// Распределение равномерное
	
	//Случайная выборка при повторном запуске программы
	/*std::random_device random;
	std::mt19937 generation(random());*/

	//Одинаковая выборка при повторном запуске программы
	std::mt19937 generation(std::rand());

	std::uniform_real_distribution<double> distributionDistance(-sightAccuracy / 2, sightAccuracy / 2);
	
	distanceInaccuracy = distributionDistance(generation);
	// Определим угол падения для "неправильной" дальности (градусы)
	angleForDistanceInaccuracy = interpol.Interpol(distance, incidenceAngle, (distanceOfTarget + distanceInaccuracy), 4);
	// Срединную ошибку стрельбы по вертикали, обусловленную срединной ошибкой определения дальности до цели, вычисляют по зависимости
	E = abs(distanceInaccuracy) / 4 * tan(abs(angleForDistanceInaccuracy * pi / 180));
	// Среднеквадратическое отклонение 
	sigmaY = 1.48 * E;
	// Модуль отклонения СТП по вертикали
	std::normal_distribution<double> distributionY(0, sigmaY);
	verticalOffsetFromDistance = distributionY(generation);

	while ((distanceInaccuracy < 0 && verticalOffsetFromDistance > 0) ||
		   (distanceInaccuracy > 0 && verticalOffsetFromDistance < 0))
	{
		verticalOffsetFromDistance = distributionY(generation);
	}

	return glm::dvec2 (0, verticalOffsetFromDistance);
}

double RWS::FindSightAccuracy(double sightAccuracy)
{
	Logger::writeLog("RWS::FindSightAccuracy is running", spdlog::level::info);

	if (sightAccuracy < 0)
	{
		throw std::logic_error("Error. Sight Accuracy < 0");
	}

	// Нет погрешности
	if (sightAccuracy == 0.0)
	{
		return 0.0;
	}

	// Определяем, насколько ошибся прицел-дальномер: определил дистанцию ближе на -sightAccuracy/2 или дальше на sightAccuracy/2 
	// Распределение равномерное

	//Случайная выборка при повторном запуске программы
	/*std::random_device random;
	std::mt19937 generation(random());*/

	//Одинаковая выборка при повторном запуске программы
	std::mt19937 generation(std::rand());

	std::uniform_real_distribution<double> distributionDistance(-sightAccuracy / 2, sightAccuracy / 2);
	return (distributionDistance(generation));
}

glm::dvec2 RWS::FindAimingPoint(double distanceOfTarget, double MOA)
{
	// MOA - Minute of angle, характеристика кучности. Конус, образованный отклонением предельной линии разброса на +- МОА относительно линии визирования
	// 1 МОА дает разброс выстрелов, которые на дистанции 100 м укладываются в окружность диаметром 2,908 см
	// 2 MOA на 100 метрах дает разброс в 5.816 см соответственно
	// Экспериментально принято, что погрешность прицеливания от испытуемого ДУБМ - не более +- 1 МОА (то есть суммарный угол - 2 МОА) (Будет варьироваться в зависимости от типа применяемых ДУБМ)
	// Принято, что точка прицеливания с равной вероятностью может оказаться в любой точке в рамках окружности
	// На каждом временном шаге точка прицеливания меняется (при повороте турели)
	// Координаты точки смещенного прицеливания считаются относительно условного нуля
	Logger::writeLog("RWS::FindAimingPoint is running", spdlog::level::info);

	// Проверка положительного значения МОА
	if (MOA < 0)
	{
		Logger::writeLog("Error. MOA < 0", spdlog::level::err);
		throw std::logic_error("Error. MOA < 0");
	}

	glm::dvec2 aimingPointCoordinates;

	// Перевод в метры 1 МОА на 100 метрах
	this->spreadAt100Meters1MOA = 2.908 / 100;

	// Окружность возможного смещения точки прицеливания, получаемая на дистанции 100 м
	this->spreadAt100Meters = MOA * spreadAt100Meters1MOA;

	// Генератор координат точки прицеливания на 100 м (в данном случае получается квадрат с длиной сторон, равной диаметру окружности)

	std::random_device random;
	//Случайная выборка при повторном запуске программы
	//std::mt19937 generation(random);

	//Одинаковая выборка при повторном запуске программы
	std::mt19937 generation(std::rand());
	std::uniform_real_distribution<double> distribution(-spreadAt100Meters / 2, spreadAt100Meters / 2);

	// Отсечение вариантов таким образом, чтобы точки прицеливания укладывались в окружность 
	// (другим способом равномерное распределение сделать не получилосб)
	while (true)
	{
		this->xAimingPoint = distribution(generation);
		this->yAimingPoint = distribution(generation);

		if (sqrt(pow(xAimingPoint, 2) + pow(yAimingPoint, 2)) > spreadAt100Meters / 2)
		{
			continue;
		}

		else
		{
			break;
		}
	}

	// Пересчет точки прицеливания в зависимости от длины наклонной дальности
	aimingPointCoordinates = glm::dvec2(xAimingPoint / 100 * distanceOfTarget, yAimingPoint / 100 * distanceOfTarget);
	return aimingPointCoordinates;

}

double RWS::FindTurretRotationTime(RWSCurrentPosition& turretPosition, LeadPointPositionForRWS leadPointPos,  RWSRotationParameters rwsRotationParameters, TypeDrive typeOfDrive)
{
	// Elevation angle (угол возвышения) - угол между горизонтом и осью канала ствола
	// Horizontal angle - угол в плоскости XZ. Отсчитывается от оси X по часовой стрелке, если смотреть сверху (похоже на азимут, но линия отсчета - ось X, а не направление на север)
	// Входные данные определены относительно локальной системы координат ДУБМ
	// По задумке ось Х локальной системы координат направлена вдоли оси ствола в исходной позиции
	// min и max горизонтальные углы измеряются относительно оси X (+ по часовой, - против часовой)
	// угол возвышения положителен, если ствол направлен вверх относительно горизонта
	// углы - градусы, угловые скорости - градусы/сек
	Logger::writeLog("RWS::FindAimingPoint is running", spdlog::level::info);
	// Проверка правильности записи входных данных
	if (turretPosition.GetTurretCurrentHorizontalAngle() < 0 || turretPosition.GetTurretCurrentHorizontalAngle() > 360)
	{
		Logger::writeLog("The input value of the current horizontal angle is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the current horizontal angle is incorrectly set");

		return 0.0;
	}

	if (leadPointPos.GetHorizontalAngleToLeadPoint() < 0 || leadPointPos.GetHorizontalAngleToLeadPoint() > 360)
	{
		Logger::writeLog("The input value of the lead point horizontal angle is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the lead point horizontal angle is incorrectly set");

		return 0.0;
	}

	if (turretPosition.GetTurretCurrentElevationAngle() > 90 || turretPosition.GetTurretCurrentElevationAngle() < -90)
	{
		Logger::writeLog("The input value of the current elevation angle is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the current elevation angle is incorrectly set");

		return 0.0;
	}

	if (leadPointPos.GetElevationAngleToLeadPoint() > 90 || leadPointPos.GetElevationAngleToLeadPoint() < -90)
	{
		Logger::writeLog("The input value of the lead point elevation angle is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the lead point elevation angle is incorrectly set");

		return 0.0;
	}

	if ((rwsRotationParameters.GetTurretMaxElevationAngle() > 90 ) ||
		(rwsRotationParameters.GetTurretMinElevationAngle() < -90))
	{
		Logger::writeLog("The input value of the elevation angle limits is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the elevation angle limits is incorrectly set");

		return 0.0;
	}

	
	// По умолчанию максимальный и минимальный ограничительные углы по часовой стрелке соответствуют тем, что заданы во входных аргументах
	double minHorizontalAngle = rwsRotationParameters.GetTurretMinHorizontalAngle();
	double maxHorizontalAngle = rwsRotationParameters.GetTurretMaxHorizontalAngle();

	// Пересчет горизонтальных углов относительно оси (x) по часовой стрелке
	if (rwsRotationParameters.GetTurretMinHorizontalAngle() < 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() > 0)
	{
		minHorizontalAngle = rwsRotationParameters.GetTurretMaxHorizontalAngle();
		maxHorizontalAngle = 360 - abs(rwsRotationParameters.GetTurretMinHorizontalAngle());
	}

	if (rwsRotationParameters.GetTurretMinHorizontalAngle() <= 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() <= 0)
	{
		minHorizontalAngle = 360 - abs(rwsRotationParameters.GetTurretMinHorizontalAngle());
		maxHorizontalAngle = 360 - abs(rwsRotationParameters.GetTurretMaxHorizontalAngle());
	}


	// Проверка того, что текущее положение пушки в горизонтальной плоскости возможно
	if ((rwsRotationParameters.GetTurretMinHorizontalAngle() < 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() > 0) &&
		(turretPosition.GetTurretCurrentHorizontalAngle() < maxHorizontalAngle && turretPosition.GetTurretCurrentHorizontalAngle() > minHorizontalAngle))
	{
		Logger::writeLog("The input value of the elevation angle limits is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the current horizontal angle is incorrectly set");

		return 0.0;
	}

	if (((rwsRotationParameters.GetTurretMinHorizontalAngle() >= 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() >= 0) ||
		(rwsRotationParameters.GetTurretMinHorizontalAngle() <= 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() <= 0)) &&
		(turretPosition.GetTurretCurrentHorizontalAngle() > maxHorizontalAngle || turretPosition.GetTurretCurrentHorizontalAngle() < minHorizontalAngle))
	{
		Logger::writeLog("The input value of the current horizontal angle is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the current horizontal angle is incorrectly set");

		return 0.0;
	}

	// Проверка того, что текущее возвышение пушки возможно
	if ((turretPosition.GetTurretCurrentElevationAngle() > rwsRotationParameters.GetTurretMaxElevationAngle()) || 
		(turretPosition.GetTurretCurrentElevationAngle() < rwsRotationParameters.GetTurretMinElevationAngle()))
	{
		Logger::writeLog("The input value of the current elevation angle is incorrectly set", spdlog::level::err);
		throw std::logic_error("The input value of the current elevation angle is incorrectly set");
		return 0.0;
	}



	// По умолчанию разворот пушки считается через разность углов. Это вычисление характерно для большинства случаев
	// В исключениях разворот пушки будет считаться по-другому с дальнейшей перезаписью переменной
	horizontalAngleRotation = leadPointPos.GetHorizontalAngleToLeadPoint() - turretPosition.GetTurretCurrentHorizontalAngle();

	// Проверка того, можно ли развернуть пушку к точке упреждения (для того случая, когда пределы разных знаков)
	if ((rwsRotationParameters.GetTurretMinHorizontalAngle() < 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() > 0) &&
		(leadPointPos.GetHorizontalAngleToLeadPoint() < maxHorizontalAngle && leadPointPos.GetHorizontalAngleToLeadPoint() > minHorizontalAngle))
	{
		// Пушку нельзя развернуть в точку упреждения, значит разворачиваем до ближайшего предела
		isHorizontalRotation = false;
		// Доворот до минимума, отсчитываемого по часовой стрелке от оси (X)
		if ((leadPointPos.GetHorizontalAngleToLeadPoint() - minHorizontalAngle) <= (maxHorizontalAngle - leadPointPos.GetHorizontalAngleToLeadPoint()))
		{
			if (minHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle() >= 0)
			{
				horizontalAngleRotation = minHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle();
			}

			else
			{
				horizontalAngleRotation = 360 + (minHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle());
			}
		}

		// Доворот до максимума
		else
		{
			if (maxHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle() >= 0)
			{
				horizontalAngleRotation = -(360 - maxHorizontalAngle + turretPosition.GetTurretCurrentHorizontalAngle());
			}

			else
			{
				horizontalAngleRotation = -(turretPosition.GetTurretCurrentHorizontalAngle() - maxHorizontalAngle);
			}
		}
	}

	// Проверка того, можно ли развернуть пушку к точке упреждения (для того случая, когда пределы одинаковых знаков)
	if (((rwsRotationParameters.GetTurretMinHorizontalAngle() >= 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() >= 0) ||
		(rwsRotationParameters.GetTurretMinHorizontalAngle() <= 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() <= 0)) &&
		(leadPointPos.GetHorizontalAngleToLeadPoint() > maxHorizontalAngle || leadPointPos.GetHorizontalAngleToLeadPoint() < minHorizontalAngle))
	{
		isHorizontalRotation = false;

		if (leadPointPos.GetHorizontalAngleToLeadPoint() > minHorizontalAngle)
		{
			// Доворот до минимума
			if ((360 - (leadPointPos.GetHorizontalAngleToLeadPoint() - minHorizontalAngle)) < (leadPointPos.GetHorizontalAngleToLeadPoint() - maxHorizontalAngle))
			{
				horizontalAngleRotation = minHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle();
			}
			// Доворот до максимума
			else
			{
				horizontalAngleRotation = maxHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle();
			}
		}

		else
		{
			// Доворот до минимума
			if ((minHorizontalAngle - leadPointPos.GetHorizontalAngleToLeadPoint()) < (360 - (maxHorizontalAngle - leadPointPos.GetHorizontalAngleToLeadPoint())))
			{
				horizontalAngleRotation = minHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle();
			}
			// Доворот до максимума
			else
			{
				horizontalAngleRotation = maxHorizontalAngle - turretPosition.GetTurretCurrentHorizontalAngle();
			}
		}
	}

	// Если можно развернуть пушку по горизонтали, но максимально возможный разворот пушки - секторный (не равный 360 градусам), 
	// то развернуть пушку можно только по одному направлению - либо по часовой стрелке, либо против
	if (isHorizontalRotation == true && isElevationRotation == true && !(rwsRotationParameters.GetTurretMinHorizontalAngle() == 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() == 360))
	{
		if (rwsRotationParameters.GetTurretMinHorizontalAngle() < 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() >= 0)
		{
			if (leadPointPos.GetHorizontalAngleToLeadPoint() >= 180 && turretPosition.GetTurretCurrentHorizontalAngle() <= 180)
			{
				horizontalAngleRotation = -(360 - (leadPointPos.GetHorizontalAngleToLeadPoint() - turretPosition.GetTurretCurrentHorizontalAngle()));
			}

			if (leadPointPos.GetHorizontalAngleToLeadPoint() < 180 && turretPosition.GetTurretCurrentHorizontalAngle() > 180)
			{
				horizontalAngleRotation = 360 + (leadPointPos.GetHorizontalAngleToLeadPoint() - turretPosition.GetTurretCurrentHorizontalAngle());
			}
		}
	}

	// В случае возможности вращения на 360 градусов определим наименьший угол поворота (по часовой или против часовой)
	if (isHorizontalRotation == true && rwsRotationParameters.GetTurretMinHorizontalAngle() == 0 && rwsRotationParameters.GetTurretMaxHorizontalAngle() == 360)
	{
		if (leadPointPos.GetHorizontalAngleToLeadPoint() >= turretPosition.GetTurretCurrentHorizontalAngle())
		{
			if ((leadPointPos.GetHorizontalAngleToLeadPoint() - turretPosition.GetTurretCurrentHorizontalAngle()) <= 180)
			{
				horizontalAngleRotation = leadPointPos.GetHorizontalAngleToLeadPoint() - turretPosition.GetTurretCurrentHorizontalAngle();
			}

			else
			{
				horizontalAngleRotation = -(360 - leadPointPos.GetHorizontalAngleToLeadPoint() + turretPosition.GetTurretCurrentHorizontalAngle());
			}
		}

		else
		{
			if ((turretPosition.GetTurretCurrentHorizontalAngle() - leadPointPos.GetHorizontalAngleToLeadPoint()) <= 180)
			{
				horizontalAngleRotation = -(turretPosition.GetTurretCurrentHorizontalAngle() - leadPointPos.GetHorizontalAngleToLeadPoint());
			}

			else
			{
				horizontalAngleRotation = 360 - turretPosition.GetTurretCurrentHorizontalAngle() + leadPointPos.GetHorizontalAngleToLeadPoint();
			}
		}
	}

	// Проверка того, можно ли развернуть пушку к точке упреждения (проверка угла возвышения)
	if ((leadPointPos.GetElevationAngleToLeadPoint() > rwsRotationParameters.GetTurretMaxElevationAngle()) || 
		(leadPointPos.GetElevationAngleToLeadPoint() < rwsRotationParameters.GetTurretMinElevationAngle()))
	{
		// Нельзя полностью поднять / опустить ствол
		isElevationRotation = false;

		// Поднимаем максимум вверх
		if (leadPointPos.GetElevationAngleToLeadPoint() >= 0)
		{
			elevationAngleRotation = (rwsRotationParameters.GetTurretMaxElevationAngle() - turretPosition.GetTurretCurrentElevationAngle());
		}
		// Опускаем максимум вниз
		else
		{
			elevationAngleRotation = (rwsRotationParameters.GetTurretMinElevationAngle() - turretPosition.GetTurretCurrentElevationAngle());
		}
	}

	// Разворот пушки на заданный угол возвышения
	// Если ствол поднимается вверх от горизонта, то знак +, если вниз, то знак -
	if (isElevationRotation == true)
	{
		elevationAngleRotation = (leadPointPos.GetElevationAngleToLeadPoint() - turretPosition.GetTurretCurrentElevationAngle());
	}


	// Время на разворот и возвышение 
	elevationRotationTime  = abs(elevationAngleRotation)  / rwsRotationParameters.GetTurretElevationRotationSpeed();
	horizontalRotationTime = abs(horizontalAngleRotation) / rwsRotationParameters.GetTurretHorizontalRotationSpeed();


	// Перезапись положения пушки после разворота
	if ((turretPosition.GetTurretCurrentHorizontalAngle() + horizontalAngleRotation) > 360)
	{
		turretPosition.SetTurretCurrentHorizontalAngle(horizontalAngleRotation - (360 - turretPosition.GetTurretCurrentHorizontalAngle()));
	}
	
	else if ((turretPosition.GetTurretCurrentHorizontalAngle() + horizontalAngleRotation) < 0)
	{
		turretPosition.SetTurretCurrentHorizontalAngle(360 - abs(turretPosition.GetTurretCurrentHorizontalAngle() + horizontalAngleRotation));
	}

	else
	{
		turretPosition.SetTurretCurrentHorizontalAngle(turretPosition.GetTurretCurrentHorizontalAngle() + horizontalAngleRotation);
	}
	
	turretPosition.SetTurretCurrentElevationAngle(turretPosition.GetTurretCurrentElevationAngle() + elevationAngleRotation);



	switch (typeOfDrive)
	{

	//////////////////////////////////////////////////
	
	// Случай, когда привода работают последовательно (сначала наводка по горизонтали, потом по вертикали)
	// Как это выглядит https://youtu.be/oc9CIJN9Uk0?si=8p9274iyhAu9zIhT

	case (WithoutServo):

	//////////////////////////////////////////////////

	{
		return (horizontalRotationTime + elevationRotationTime);
	}
	break;

	//////////////////////////////////////////////////

	// Случай, когда привода работают параллельно (привод поворота в горизонтали и привод поворота на возвышение не зависят друг от друга)
	// Как это выглядит https://youtube.com/shorts/DGxsu5oYdvQ?si=hyvbyMo1qqlo_vys
	
	case (WithServo):

	//////////////////////////////////////////////////

	{
		if (horizontalRotationTime >= elevationRotationTime)
		{
			return (horizontalRotationTime);
		}

		else
		{
			return (elevationRotationTime);
		}
	}
	break;
	}
}

glm::dvec3 RWS::FindImaginaryTargetPosition(glm::dvec3 shootingPosition, glm::dvec3 realTargetPosition, double MOA, double sightAccuracy)
{
	glm::dvec3 imaginaryTargetPosition = realTargetPosition;

	double distanceToTarget = glm::distance(shootingPosition, realTargetPosition);

	// Нормаль к картинной плоскости
	glm::dvec3 normal = glm::normalize(realTargetPosition - shootingPosition);

	// Вспомогательный вектор
	glm::dvec3 temp = glm::abs(normal.y) < 0.999 ? glm::dvec3(0, 1, 0) : glm::dvec3(1, 0, 0);

	// Первый ортогональный вектор картинной плоскости (горизонтальный)
	glm::dvec3 firstOrthogonalVector = glm::normalize(glm::cross(normal, temp));

	// Второй ортогональный вектор картинной плоскости (вертикальный)
	glm::dvec3 secondOrthogonalVector = -glm::normalize(glm::cross(normal, firstOrthogonalVector));
	
	RWS rws;

	// Смещение точки прицеливания в картинной плоскости, согласно МОА
	glm::dvec2 aimingPointCoordinates2D = rws.FindAimingPoint(distanceToTarget, MOA);

	// Координаты мнимого БПЛА из-за ошибки прицеливания
	imaginaryTargetPosition = realTargetPosition + aimingPointCoordinates2D.x * firstOrthogonalVector + aimingPointCoordinates2D.y * secondOrthogonalVector;

	// Ошибка измерения дальности дальномером
	double distanceAccuracy = rws.FindSightAccuracy(sightAccuracy);

	// Координаты мнимого БПЛА из-за ошибки прицеливания и ошибки определения дальности до него после прицеливания
	imaginaryTargetPosition = imaginaryTargetPosition + glm::normalize(imaginaryTargetPosition - shootingPosition) * distanceAccuracy;

	return imaginaryTargetPosition;
}