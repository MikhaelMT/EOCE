#include "FCS.h"
#include "logger.h"
#include <stdexcept>
#include <vector>

#include "Utilities.h"
#include "ShootingModel.h"

void FireControlSystem::CalculateLeadPointViaSpeed(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 moveDirection, double speed, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap)
{
	Logger::writeLog("FCS::CalculateLeadPointViaSpeed is running", spdlog::level::info);

	if (typeOfMovement == TargetMovement::rectilinear) {
		std::vector<double>distance;
		std::vector<double>ETA;

		for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); ++iterator)
		{
			distance.push_back(iterator->first);
			ETA.push_back(iterator->second);
		}

		double eta = Utilities::Interpol(distance, ETA, distanceToTarget, 4);
		glm::dvec3 velocity = glm::normalize(moveDirection) * speed;

		leadPoint = targetPosition + velocity*eta;
	}
	else
	{
		throw std::logic_error("Hypothetic not realised");
	}
}

void FireControlSystem::CalculateLeadPointViaSpeedAndAimPoint(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 moveDirection, int aimingPoint,
	double timeBetweenShots, double speed, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap)
{
	Logger::writeLog("FCS::CalculateLeadPointViaSpeedAndAimPoint is running", spdlog::level::info);
	if (typeOfMovement == TargetMovement::rectilinear) {
		std::vector<double>distance;
		std::vector<double>ETA;

		for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); ++iterator)
		{
			distance.push_back(iterator->first);
			ETA.push_back(iterator->second);
		}


		glm::dvec3 velocity = glm::normalize(moveDirection) * speed;

		eta = FindETA(shootingPosition, targetPosition, velocity, distanceToTarget, estimatedTimeToArrivalMap);

		//Не используется в вычислениях в shooting model с сопровождением
		leadPoint = targetPosition + velocity * (eta+(aimingPoint-1)*timeBetweenShots);
	}
	else
	{
		throw std::logic_error("Hypothetic not realised");
	}
}

void FireControlSystem::CalculateLeadPointViaSpeedAndAimPoint(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap)
{
	Logger::writeLog("FCS::CalculateLeadPointViaSpeedAndAimPoint is running", spdlog::level::info);
	if (typeOfMovement == TargetMovement::rectilinear) {
		std::vector<double>distance;
		std::vector<double>ETA;

		for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); ++iterator)
		{
			distance.push_back(iterator->first);
			ETA.push_back(iterator->second);
		}

		eta = FindETA(shootingPosition, targetPosition, velocity, distanceToTarget, estimatedTimeToArrivalMap);
		//-1 Поскольку первый выстрел вычисляется как время полета пули до цели
		//Не используется в вычислениях в shooting model с сопровождением
		leadPoint = targetPosition + velocity * (eta + (aimingPoint-1) * timeBetweenShots);
	}

	else
	{
		throw std::logic_error("Hypothetic not realised");
	}
}

void FireControlSystem::CalculateLeadPointViaSpeedAndAimPoint3D(RWS& rws, Transform weaponSystemTransform, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots, ExternalBallisticsData& externalBallisticsData, ExternalBallistics& externalBallistics, FireControlSystem::TypeOfLead typeOfLead, std::optional<size_t> shotId)
{
	if (typeOfMovement == TargetMovement::rectilinear) {

		auto shootingPosition = weaponSystemTransform.position;
		
		// Находим время "совпадения" координаты пули и цели в плоскости внешней баллистики (2D), без учета смещения пули по оси Z
		eta3D = FindETA3D(shootingPosition, targetPosition, velocity, externalBallisticsData, externalBallistics);

		if (!eta3D)
		{
			//Нельзя интерполировать данные по внешней баллистике для первой пули в очереди
			leadPoint3D = std::nullopt;
			return;

		}

		else
		{
			glm::dvec3 newLeadPoint3D;
			LeadPointPositionForRWS lPP{};

			//Время поворота турели к ТУ
			rotationTime = 0;

			//Задаем расчет ТУ с cогласованием последовательности действий - 1. развернуть турель 2. стрельнуть 3. перезарядить оружие 4. стрельнуть ... n. идеальный i-й выстрел пересекается с БПЛА
			LeadPointConsecutiveComponents components;
			components.includeBulletFlightTime = true;
			components.includeTimeBetweenShots = true;
			components.includeTurretRotation   = true;

			//Флаг для определения, была ли изменена формула для расчета ТУ FindLeadPointWithConsecutiveComponents()
			bool leadPointFormulaSwitching = false;

			do
			{
				//Каждый раз в цикле "возвращаем" разворот турели в исходный
				auto rwsPosition = rws.rwsCurrentPosition;

				//Находим точку упреждения с учетом aimingPoint в плоскости внешней баллистики (2D), без учета смещения пули по оси Z
				//-1 Поскольку первый выстрел вычисляется как время полета пули до цели
				leadPoint3D = FindLeadPointWithConsecutiveComponents(components, targetPosition, velocity, aimingPoint, timeBetweenShots, rotationTime);

				ShootingModel magnitude;

				// Пересчитываем координаты ТУ в плоскости внешней баллистики (2D), без учета смещения пули по оси Z
				glm::dvec2 pointCoordinates2D = { magnitude.FindDistanceOfTargetProjectionXZ(shootingPosition, *leadPoint3D),  (*leadPoint3D).y - shootingPosition.y};

				//Находим время полета и обновляем данные по внешней баллистике для траектории, учитывающей время между выстрелами
				if (!externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D).has_value()) 
				{
					//Нельзя интерполировать данные по внешней баллистике для n-й пули в очереди
					leadPoint3D = std::nullopt;
					return;
				}

				//Определяем интерполированные данные внешней баллистики
				externalBallisticsData.idealInterpolatedBallistics = externalBallistics.FindInterpolatedTrajectoryParams(externalBallisticsData.externalBallisticsMap);

				//Проецируем ТУ на траекторию баллистики в плоскости XZ
				auto coordinateXZ = FindCircleCurveIntersection(shootingPosition, externalBallisticsData.idealInterpolatedBallistics, *leadPoint3D);

				//Обновляем данные по внешней баллистике с учетом смещения пули по Z от деривации
				pointCoordinates2D.x = coordinateXZ.x;

				//Находим время прилета БПЛА в ТУ с учетом отклонения пули по оси Z 
				auto etaForAimingPoint = externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D);

				//Находим новое время прилета пули в "идеальную ТУ" с учетом всех смещений (обновляем цикл, пока время прилета БПЛА не совпадет с временем прилета пули в точку на n-й выстрел в очереди)
				while (abs(*etaForAimingPoint - *eta3D) > 0.001)
				{
					*eta3D = *etaForAimingPoint;

					leadPoint3D = FindLeadPointWithConsecutiveComponents(components, targetPosition, velocity, aimingPoint, timeBetweenShots, rotationTime);

					pointCoordinates2D = { magnitude.FindDistanceOfTargetProjectionXZ(shootingPosition, *leadPoint3D),  (*leadPoint3D).y - shootingPosition.y };
					
					if (!externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D).has_value())
					{
						//Нельзя интерполировать данные по внешней баллистике для n-й пули в очереди c учетом деривации пули
						leadPoint3D = std::nullopt;
						return;
					}
					
					externalBallisticsData.idealInterpolatedBallistics = externalBallistics.FindInterpolatedTrajectoryParams(externalBallisticsData.externalBallisticsMap);
					coordinateXZ = FindCircleCurveIntersection(shootingPosition, externalBallisticsData.idealInterpolatedBallistics, *leadPoint3D);
					pointCoordinates2D.x = coordinateXZ.x;
					etaForAimingPoint = externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D);
				}

				//Обновляем данные по внешней баллистике
				externalBallisticsData.idealInterpolatedBallistics = externalBallistics.FindInterpolatedTrajectoryParams(externalBallisticsData.externalBallisticsMap);

				//Определяем угол разворота координат баллистики и ствола
				rotationAngleXZ = CalculateRotationAngleXZ(weaponSystemTransform, glm::dvec3(pointCoordinates2D.x, pointCoordinates2D.y, coordinateXZ.y), *leadPoint3D);

				//Угол возвышения ствола равен найденному идеальному углу бросания
				lPP.SetElevationAngleToLeadPoint(externalBallisticsData.idealInterpolatedBallistics.begin()->first);

				//Угол горизонтального разворота ствола нашли согласно совмещению отклоненной из-за деривации пули с координатой цели в плоскости XZ
				lPP.SetHorizontalAngleToLeadPoint(rotationAngleXZ);
				
				//Определяем, сколько времени будет разворачиваться турель на найденные углы
				rotationTime = rws.FindTurretRotationTime(rwsPosition, lPP, rws.rotationParams, RWS::WithServo);

				if (abs(rwsPosition.GetTurretCurrentHorizontalAngle() - lPP.GetHorizontalAngleToLeadPoint()) > 0.001 || abs(rwsPosition.GetTurretCurrentElevationAngle() - lPP.GetElevationAngleToLeadPoint()) > 0.001)
				{
					// Турель не может развернуться на заданные углы, она развернута до ближайших предельных углов
					leadPoint3D = std::nullopt;
					return;
				}
				
				//Определяем, куда сдвинулся БПЛА за время разворота турели
				newLeadPoint3D = FindLeadPointWithConsecutiveComponents(components, targetPosition, velocity, aimingPoint, timeBetweenShots, rotationTime);

				////Мы нашли нужную ТУ. Проверяем локальные условия для случая сопровождения цели
				if (abs(newLeadPoint3D.x - (*leadPoint3D).x) <= 0.001 && abs(newLeadPoint3D.y - (*leadPoint3D).y) <= 0.001 && abs(newLeadPoint3D.z - (*leadPoint3D).z) <= 0.001)
				{ 
					//Если турель развочаривается быстрее, чем патрон оказывается в патроннике, то считаем заново ТУ по времени досылания следующего патрона 
					//Досылание патрона и разворот турели происходят параллельно
					if (typeOfLead == TypeOfLead::tracking && rotationTime < timeBetweenShots && *shotId > 1 && leadPointFormulaSwitching == false)
					{
						components.includeBulletFlightTime = true;
						components.includeTimeBetweenShots = true;
						components.includeTurretRotation = false;
						aimingPoint = 2;

						//Обнуляем точку упреждения
						leadPoint3D = glm::dvec3(0.0, 0.0, 0.0);

						//Возвращаем данные eta к значениям перед началом цикла
						eta3D = FindETA3D(shootingPosition, targetPosition, velocity, externalBallisticsData, externalBallistics);

						//Ставим флаг, что мы изменили формулу для расчета ТУ
						leadPointFormulaSwitching = true;
						continue;
					}
				}

				//Продолжаем вышеописанный цикл, пока координата прилета пули не совпадет с координатой прилета БПЛА с учетом разворота турели и n-го числа выстрелов
			} while (abs(newLeadPoint3D.x - (*leadPoint3D).x) > 0.001 || abs(newLeadPoint3D.y - (*leadPoint3D).y) > 0.001 || abs(newLeadPoint3D.z - (*leadPoint3D).z) > 0.001);
			
			//Мы нашли углы поворота, повернули турель и зафиксировали положение
			rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(lPP.GetElevationAngleToLeadPoint());
			rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(lPP.GetHorizontalAngleToLeadPoint());

			for (auto& coordinates : externalBallisticsData.idealInterpolatedBallistics.begin()->second)
			{
				//Развернули данные по внешней баллистике на найденный горизонтальный угол
				RotateCoordinatesInCoordinateSystem(glm::dvec3(0, 1, 0), rotationAngleXZ, coordinates.x, coordinates.y, coordinates.z);
			}
		}
	}

	else
	{
		throw std::logic_error("Hypothetic not realised");
	}

}

void FireControlSystem::CalculateLeadPointViaSpeedAndAimPoint(RWS rws, glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap)
{
	Logger::writeLog("FCS::CalculateLeadPointViaSpeedAndAimPoint is running", spdlog::level::info);
	if (typeOfMovement == TargetMovement::rectilinear) {
		std::vector<double>distance;
		std::vector<double>ETA;

		for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); ++iterator)
		{
			distance.push_back(iterator->first);
			ETA.push_back(iterator->second);
		}

		glm::dvec3 targetPosRelShotP;

		double rotationTime = 0;

		double summaryRotationTime=0;
		//Цикл наведения турели на цель
		do
		{
			//Нахождение ТУ
			eta = FindETA(shootingPosition, targetPosition, velocity, distanceToTarget, estimatedTimeToArrivalMap);
			//-1 Поскольку первый выстрел вычисляется как время полета пули до цели
			//Не используется в вычислениях в shooting model с сопровождением

			leadPoint = targetPosition + velocity * (eta + (aimingPoint - 1) * timeBetweenShots);
			//-------------------------------------------------------------------------------------------------

			targetPosRelShotP = leadPoint;
			targetPosRelShotP = glm::normalize(targetPosRelShotP);

			glm::dvec2 targetPosRelShotPXZ = glm::dvec2(targetPosRelShotP.x, targetPosRelShotP.z);
			targetPosRelShotPXZ = glm::normalize(targetPosRelShotPXZ);

			//Временный блок кода для определения углов наведения
			double horizontalAxisAngle = glm::orientedAngle(glm::dvec2(1.0, 0.0), glm::dvec2(targetPosRelShotPXZ.x, targetPosRelShotPXZ.y));
			horizontalAxisAngle = glm::degrees(horizontalAxisAngle);
			if (horizontalAxisAngle < 0) {
				horizontalAxisAngle = 360 - abs(horizontalAxisAngle);
			}

			double elevationAngle = std::atan2(targetPosRelShotP.y, std::sqrt(targetPosRelShotP.x * targetPosRelShotP.x + targetPosRelShotP.z * targetPosRelShotP.z));
			elevationAngle = glm::degrees(elevationAngle);

			LeadPointPositionForRWS lPP{};
			lPP.SetElevationAngleToLeadPoint(elevationAngle);
			lPP.SetHorizontalAngleToLeadPoint(horizontalAxisAngle);
			//-------------------------------------------------------------------------------------------------

			rotationTime = rws.FindTurretRotationTime(rws.rwsCurrentPosition, lPP, rws.rotationParams, RWS::WithServo);
			summaryRotationTime += rotationTime;
			targetPosition = targetPosition + velocity * rotationTime;
		} while (rotationTime > 0.0001);
		this->rotationTime = summaryRotationTime;
		eta = FindETA(shootingPosition, targetPosition, velocity, distanceToTarget, estimatedTimeToArrivalMap);
		leadPoint = targetPosition + velocity * (eta + (aimingPoint - 1) * timeBetweenShots);
		movedPosition = targetPosition;
	}
	else
	{
		throw std::logic_error("Hypothetic not realised");
	}
}

void FireControlSystem::CalculateLeadPointViaSpeedAndAimPoint(RWS* rws, glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap)
{
	Logger::writeLog("FCS::CalculateLeadPointViaSpeedAndAimPoint is running", spdlog::level::info);
	if (typeOfMovement == TargetMovement::rectilinear) {
		std::vector<double>distance;
		std::vector<double>ETA;

		for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); ++iterator)
		{
			distance.push_back(iterator->first);
			ETA.push_back(iterator->second);
		}

		glm::dvec3 targetPosRelShotP;

		double rotationTime = 0;

		double summaryRotationTime = 0;
		//Цикл наведения турели на цель
		do
		{
			//Нахождение ТУ
			eta = FindETA(shootingPosition, targetPosition, velocity, distanceToTarget, estimatedTimeToArrivalMap);
			//-1 Поскольку первый выстрел вычисляется как время полета пули до цели
			//Не используется в вычислениях в shooting model с сопровождением

			leadPoint = targetPosition + velocity * (eta + (aimingPoint - 1) * timeBetweenShots);
			//-------------------------------------------------------------------------------------------------

			targetPosRelShotP = leadPoint;
			targetPosRelShotP = glm::normalize(targetPosRelShotP);

			glm::dvec2 targetPosRelShotPXZ = glm::dvec2(targetPosRelShotP.x, targetPosRelShotP.z);
			targetPosRelShotPXZ = glm::normalize(targetPosRelShotPXZ);



			//Временный блок кода для определения углов наведения
			double horizontalAxisAngle = glm::orientedAngle(glm::dvec2(1.0, 0.0), glm::dvec2(targetPosRelShotPXZ.x, targetPosRelShotPXZ.y));
			horizontalAxisAngle = glm::degrees(horizontalAxisAngle);
			if (horizontalAxisAngle < 0) {
				horizontalAxisAngle = 360 - abs(horizontalAxisAngle);
			}

			double elevationAngle = std::atan2(targetPosRelShotP.y, std::sqrt(targetPosRelShotP.x * targetPosRelShotP.x + targetPosRelShotP.z * targetPosRelShotP.z));
			elevationAngle = glm::degrees(elevationAngle);

			LeadPointPositionForRWS lPP{};
			lPP.SetElevationAngleToLeadPoint(elevationAngle);
			lPP.SetHorizontalAngleToLeadPoint(horizontalAxisAngle);
			//-------------------------------------------------------------------------------------------------

			rotationTime = rws->FindTurretRotationTime(rws->rwsCurrentPosition, lPP, rws->rotationParams, RWS::WithServo);
			summaryRotationTime += rotationTime;
			targetPosition = targetPosition + velocity * rotationTime;
		} while (rotationTime > 0.0001);
		this->rotationTime = summaryRotationTime;
		eta = FindETA(shootingPosition, targetPosition, velocity, distanceToTarget, estimatedTimeToArrivalMap);
		leadPoint = targetPosition + velocity * (eta + (aimingPoint - 1) * timeBetweenShots);
		movedPosition = targetPosition;
	}
	else
	{
		throw std::logic_error("Hypothetic not realised");
	}
}

//void FireControlSystem::CalculateRawLeadPoint(glm::dvec3 targetPosition, glm::dvec3 targetVelocity, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap)
//{
//
//	if (typeOfMovement == TargetMovement::rectilinear) {
//		std::vector<double>distance;
//		std::vector<double>ETA;
//
//		for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); iterator++)
//		{
//			distance.push_back(iterator->first);
//			ETA.push_back(iterator->second);
//		}
//
//		double eta = Utilities::Interpol(distance, ETA, distanceToTarget, 4);
//		glm::dvec3 velocityDistance = glm::normalize(targetVelocity) * eta;
//		leadPoint = targetPosition + velocityDistance;
//
//	}
//	else
//	{
//		throw std::logic_error("Hypothetic not realised");
//	}
//
//
//}

glm::dvec3 const& FireControlSystem::GetLeadPoint() const
{
	return leadPoint;
}

std::optional<glm::dvec3> const& FireControlSystem::GetLeadPoint3D() const
{
	return leadPoint3D;
}

double const& FireControlSystem::GetETA() const
{
	return eta;
}

double const& FireControlSystem::GetETA3D() const
{
	return *eta3D;
}

double const& FireControlSystem::GetRotationAngleXZ() const
{
	return rotationAngleXZ;
}

double const& FireControlSystem::GetTurretRotationTime() const
{
	return rotationTime;
}

void FireControlSystem::SetTargetMovement(TargetMovement typeOfMovement)
{
	this->typeOfMovement = typeOfMovement;
}

void FireControlSystem::SetTypeOfLead(TypeOfLead typeOfLead)
{
	this->typeOfLead = typeOfLead;
}

double FireControlSystem::FindETA(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap)
{
	Logger::writeLog("FCS::FindETA is running", spdlog::level::info);
	std::vector<double>distance;
	std::vector<double>ETA;

	for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); ++iterator)
	{
		distance.push_back(iterator->first);
		ETA.push_back(iterator->second);
	}


	//Полетное время
	double flightTime=0;
	double flightTimePrevious=0;
	//Время изменения полета
	double dt=1;
	double bulletETA;
	glm::dvec3 uavPosition = targetPosition;
	glm::dvec3 uavPositionPrevious = targetPosition;

	do
	{
		uavPositionPrevious = uavPosition;
		uavPosition += dt * velocity;

		flightTimePrevious = flightTime;
		flightTime += dt;


		double previousDistance = glm::distance(shootingPosition, uavPositionPrevious);

		bulletETA = Utilities::Interpol(distance, ETA, previousDistance, 4);
		if (flightTime == bulletETA) {
			break;
		}
		if (flightTime > bulletETA && dt == 1) {
			dt = 0.1;
			uavPosition = uavPositionPrevious;
			flightTime = flightTimePrevious;
		}

		if (flightTime > bulletETA && dt == 0.1) {
			dt = 0.01;
			uavPosition = uavPositionPrevious;
			flightTime = flightTimePrevious;
		}

		if (flightTime > bulletETA && dt == 0.01) {
			dt = 0.001;
			uavPosition = uavPositionPrevious;
			flightTime = flightTimePrevious;
		}

	} while (flightTime<bulletETA);

	return bulletETA;
}

std::optional<double> FireControlSystem::FindETA3D(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, ExternalBallisticsData& externalBallisticsData, ExternalBallistics& externalBallistics)
{
	Logger::writeLogData("ETA3D", spdlog::level::info);

	ShootingModel magnitude;
	// Находим координаты цели в плоскости внешней баллистики (2D)
	glm::dvec2 pointCoordinates2D = { magnitude.FindDistanceOfTargetProjectionXZ(shootingPosition, targetPosition),  targetPosition.y - shootingPosition.y};

	std::optional<double> bulletETA = externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D);

	if (bulletETA == std::nullopt)
	{
		// Нет данных времени полета к указанной точке
		return bulletETA;
	}

	glm::dvec3 newUavPosition = targetPosition + *bulletETA * velocity;

	glm::dvec2 newPointCoordinates2D = { magnitude.FindDistanceOfTargetProjectionXZ(shootingPosition, newUavPosition),  newUavPosition.y - shootingPosition.y };

	// Начало процесса приближения значения bulletETA
	while (abs(newPointCoordinates2D.x - pointCoordinates2D.x) > 0.001 || abs(newPointCoordinates2D.y - pointCoordinates2D.y) > 0.001)
	{
		pointCoordinates2D = newPointCoordinates2D;
		glm::dvec3 uavPosition = newUavPosition;

		bulletETA = externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D);

		if (bulletETA == std::nullopt)
		{
			return bulletETA;
		}

		newUavPosition = targetPosition + *bulletETA * velocity;
		newPointCoordinates2D = { magnitude.FindDistanceOfTargetProjectionXZ(shootingPosition, newUavPosition),  newUavPosition.y - shootingPosition.y };

	}

	return bulletETA;
}

double FireControlSystem::CalculateRotationAngleXZ(Transform weaponSystemTransform, glm::dvec3 pointCoordinate3D, glm::dvec3 leadPoint3D)
{
	// Координаты ТУ в локальной системе установки
	auto localLeadPointCoordinates = weaponSystemTransform.quaternion * (leadPoint3D - weaponSystemTransform.position);

	// Угол разворота ТУ относительно локальной оси X по часовой стрелке
	auto localLeadPointAngle = -glm::degrees(glm::orientedAngle(glm::dvec3(1, 0, 0), glm::normalize(glm::dvec3(localLeadPointCoordinates.x, 0, localLeadPointCoordinates.z)), glm::dvec3(0, 1, 0)));

	if (localLeadPointAngle < 0)
	{
		localLeadPointAngle = 360 - (-localLeadPointAngle);
	}

	// Угол точки прилета пули в локальной системе установки относительно оси X по часовой стрелке
	auto localArrivalPointAngle = -glm::degrees(glm::orientedAngle(glm::dvec3(1, 0, 0), glm::normalize(glm::dvec3(pointCoordinate3D.x, 0, pointCoordinate3D.z)), glm::dvec3(0, 1, 0)));

	if (localArrivalPointAngle < 0)
	{
		localArrivalPointAngle = 360 - (-localArrivalPointAngle);
	}

	// Угол разворота ствола турели/ разворота координат внешней баллистики в локальной системе относительно оси X по часовой стрелке
	double rotationAngleXZ;

	if (localArrivalPointAngle > localLeadPointAngle)
	{
		rotationAngleXZ = 360 - localArrivalPointAngle + localLeadPointAngle;
	}

	else
	{
		rotationAngleXZ = localLeadPointAngle - localArrivalPointAngle;
	}

	return rotationAngleXZ;

}

void  FireControlSystem::RotateCoordinatesInCoordinateSystem(glm::dvec3 rotationAxis, double rotationAngle, double& xСoordinate, double& yСoordinate, double& zСoordinate)
{

	glm::dmat4 rotationMatrix = glm::rotate(glm::dmat4(1.0), glm::radians(-rotationAngle), rotationAxis);

	glm::dvec4 rotatedPoint = rotationMatrix * glm::dvec4(xСoordinate, yСoordinate, zСoordinate, 1.0);

	xСoordinate = rotatedPoint.x;
	yСoordinate = rotatedPoint.y;
	zСoordinate = rotatedPoint.z;

}

glm::dvec2 FireControlSystem::FindCircleCurveIntersection(glm::dvec3 shootingPosition, std::map<double, std::vector<InterpolatedTrajectoryParameters>>& interpolatedBallistics, glm::dvec3 leadPoint3D)
{
	// Строим окружность с радиусом, равным дистанции до ТУ, из точки установки
	double circleRadius = glm::distance(glm::dvec2(shootingPosition.x, shootingPosition.z),glm::dvec2(leadPoint3D.x, leadPoint3D.z));

	// Проверяем пересечение каждого отрезка проекции траектории на плоскости XZ окружностью
	for (size_t index = 1; index < interpolatedBallistics.begin()->second.size(); ++index)

	{
		glm::dvec3 firstPoint =  { interpolatedBallistics.begin()->second[index - 1].x, interpolatedBallistics.begin()->second[index - 1].y, interpolatedBallistics.begin()->second[index - 1].z };
		glm::dvec3 secondPoint = { interpolatedBallistics.begin()->second[index].x, interpolatedBallistics.begin()->second[index].y, interpolatedBallistics.begin()->second[index].z };

		// Параметры квадратного уравнения
		double dx = secondPoint.x - firstPoint.x;
		double dz = secondPoint.z - firstPoint.z;
		double a = dx * dx + dz * dz;
		
		double b = 2 * (dx * firstPoint.x + dz * firstPoint.z);
		double c = firstPoint.x * firstPoint.x +
			       firstPoint.z * firstPoint.z -
			       circleRadius * circleRadius;

		// Дискриминант
		double D = b * b - 4 * a * c;

		if (D < 0)
		{
			continue;  // Нет пересечений
		}

		else
		{
			// Находим t (t = [0, 1], нормализованное расстояние от отрезка)
			double sqrtD = sqrt(D);
			double t1 = (-b + sqrtD) / (2 * a);
			double t2 = (-b - sqrtD) / (2 * a);

			// Проверяем, лежит ли t в [0, 1]
			auto checkT = [&](double t) -> std::optional<glm::vec2>
				{
					if (t >= 0 && t <= 1)
					{
						// Координаты относительно локальной системы координат установки
						return glm::vec2(firstPoint.x + t * dx, firstPoint.z + t * dz);
					};

					return std::nullopt;
				};

			if (auto intersection = checkT(t1)) return *intersection;
			if (auto intersection = checkT(t2)) return *intersection;
		}
	}
}


