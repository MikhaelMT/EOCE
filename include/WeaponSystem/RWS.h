#pragma once

#include <string>
#include <glm/glm.hpp>
#include <map>
#include "Utilities.h"
#include "Transform.h"

// Характеристики турели (скорость вращения, max/min углы возвышения и поворота в горизонтали)
class RWSRotationParameters
{
public:

	// Скорость наведения в горизонтальной плоскости (град./сек)
	void SetTurretHorizontalRotationSpeed(double horizontalRotationSpeed);
	// Скорость наведения в вертикальной плоскости (град./сек)
	void SetTurretElevationRotationSpeed(double elevationRotationSpeed);
	// Минимальный угол возвышения 
	void SetTurretMinElevationAngle(double minElevationAngle);
	// Максимальный угол возвышения 
	void SetTurretMaxElevationAngle(double maxElevationAngle);
	// Минимальный горизонтальный угол поворота
	void SetTurretMinHorizontalAngle(double minHorizontalAngle);
	// Максимальный горизонтальный угол поворота
	void SetTurretMaxHorizontalAngle(double maxHorizontalAngle);

	double const& GetTurretHorizontalRotationSpeed() const;
	double const& GetTurretElevationRotationSpeed() const;
	double const& GetTurretMinElevationAngle() const;
	double const& GetTurretMaxElevationAngle() const;
	double const& GetTurretMinHorizontalAngle() const;
	double const& GetTurretMaxHorizontalAngle() const;

private:

	double horizontalRotationSpeed;
	double elevationRotationSpeed;

	double minElevationAngle;
	double maxElevationAngle;

	double minHorizontalAngle;
	double maxHorizontalAngle;

};

// Разворот турели в локальной системе координат
class RWSCurrentPosition
{
public:
	void SetTurretCurrentHorizontalAngle(double currentHorizontalAngle);
	void SetTurretCurrentElevationAngle(double currentElevationAngle);

	double GetTurretCurrentHorizontalAngle();
	double GetTurretCurrentElevationAngle();

private:
	double turretCurrentElevationAngle;
	double turretCurrentHorizontalAngle;
};

// Положение цели относительно локальной СК турели
class LeadPointPositionForRWS
{
public:
	void SetHorizontalAngleToLeadPoint(double horizontalAngleToLeadPoint);
	void SetElevationAngleToLeadPoint(double elevationAngleToLeadPoint);

	double GetHorizontalAngleToLeadPoint();
	double GetElevationAngleToLeadPoint();

private:
	double horizontalAngleToLeadPoint;
	double elevationAngleToLeadPoint;

};

//Remote Weapon System
class RWS {

public:

	// БЛОК ТУРЕЛИ
	RWSCurrentPosition rwsCurrentPosition;

	RWSRotationParameters rotationParams;

	void SetId(int id);
	void SetName(std::string name);

	double const& GetId() const;
	std::string const& GetName() const;

	// Тип приводов в турели (последовательная или параллельная работа приводов)
	enum TypeDrive { WithoutServo, WithServo };
	// Определение возможности и времени установки требуемого разворота пушки 
	double FindTurretRotationTime(RWSCurrentPosition& turretPosition, LeadPointPositionForRWS leadPointPos, RWSRotationParameters rwsRotationParameters, TypeDrive typeOfDrive);

	// БЛОК ПРИЦЕЛЬНОГО КОМПЛЕКСА

	// Смещение средней точки попадания (СТП) за счет погрешности определения координаты точки прицеливания 
	// Оптика наводится не точно в геометрический центр БПЛА
	glm::dvec2 FindAimingPoint(double distanceOfTarget, double MOA);


	// Смещение СТП за счет погрешности определения дальности лазерным прицелом-дальномером (в дальнейшем нужно корректировать, пока метод приближенный)
	// Если дальность до цели определена меньше реальной, то СТП будет ниже геометрического центра
	// Если дальность до цели определена больше реальной, то СТП будет выше
	// Сейчас ошибка считается по методике стрельбы в горизонте, а не "вверх"
	glm::dvec2 FindVerticalOffsetFromDistance(double& distanceOfTarget, double sightAccuracy, std::map <double, double> estimatedIncidenceAngle);

	// Ошибка определения дальности лазерным дальномером
	double FindSightAccuracy(double sightAccuracy);

	//////////////  ОБЩЕЕ ////////////
	
	//Вычисление мнимого положения БПЛА из-за ошибки прицеливания и определения дальности до БПЛА средствами ДУБМ
	glm::dvec3 FindImaginaryTargetPosition(glm::dvec3 shootingPosition, glm::dvec3 realTargetPosition, double MOA, double sightAccuracy);

	// Тест методов
	friend class TestFindAimingPoint;
	friend class TestFindVerticalOffsetFromDistance;

private:

	int id;
	std::string name;
	double currentElevationAngle;
	double currentHorizontalAngle;
	bool   isHorizontalRotation = true;
	bool   isElevationRotation  = true;
	double horizontalAngleRotation;
	double horizontalRotationTime;
	double elevationAngleRotation;
	double elevationRotationTime;

	//Ошибка определения дальности
	double distanceInaccuracy;
	std::vector<double> distance;
	std::vector<double> incidenceAngle;
	double angleForDistanceInaccuracy;
	//Срединная ошибка стрельбы по вертикали
	double E;
	double sigmaY;
	double verticalOffsetFromDistance;

	Utilities interpol;

	//Число Пи
	double pi = 3.1415926535;
	//Окружность рассеивания на 100 метрах
	double spreadAt100Meters;
	//Окружность рассеивания на 100 метрах при 1 МОА
	double spreadAt100Meters1MOA;
	//Координата (х) смещенной точки прицеливания
	double xAimingPoint;
	//Координата (y) смещенной точки прицеливания
	double yAimingPoint;
	//Вектор координат смещенной точки прицеливания в картинной плоскости
	glm::vec2 aimingPontCoordinates;
};