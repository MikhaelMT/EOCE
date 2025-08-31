#pragma once

#include <map>

#include "glm/glm.hpp"

#include "UAV.h"
#include "ExternalBallistics.h"
#include "RWS.h"

///Класс СУО
class FireControlSystem {
public:
	enum class TargetMovement { rectilinear, hypothetical };
	enum class TypeOfLead     { withoutTracking, tracking };

	FireControlSystem() = default;

	FireControlSystem(TargetMovement typeOfMovement)
		: typeOfMovement(typeOfMovement), leadPoint(0.0, 0.0, 0.0), eta(0.0) {};

	//Функция для расчета упрежденной точки, без учета маневра и ускорения (только прямолинейное и равномерное движение цели)
	//Примечание: moveDirection указан в локальных координатах
	//Скорость в м/с
	//Точка прицеливания = 1
	void CalculateLeadPointViaSpeed(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 moveDirection, double speed, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap);
	
	//Функция для выбора упрежденной точки
	//Точка прицеливания = 1, является результатом работы функции CalculateLeadPointViaSpeed или аналогичной функции
	//Точки прицеливания = 2, 3, 4 и т.д. рассчитываются на основании времени между выстрелами(timeBetweenShots)
	//Примечание: при выборе упрежденной точки, время полета до цели (ETA) рассчитывается как ETA+(timeBetweenShots*aimingPoint)
	void CalculateLeadPointViaSpeedAndAimPoint(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 moveDirection, int aimingPoint, double timeBetweenShots, double speed,
		double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap);

	void CalculateLeadPointViaSpeedAndAimPoint(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots,
		double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap);
	
	//Аналогичная логика, как в CalculateLeadPointViaSpeedAndAimPoint, но через расчет внешней баллистики + модифицированный поиск ETA
	void CalculateLeadPointViaSpeedAndAimPoint3D(RWS& rws, Transform weaponSystemTransform, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots, ExternalBallisticsData& externalBallisticsData, ExternalBallistics& externalBallistics, FireControlSystem::TypeOfLead typeOfLead, std::optional<size_t> shotId);


	void CalculateLeadPointViaSpeedAndAimPoint(RWS rws, glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots,
		double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap);

	void CalculateLeadPointViaSpeedAndAimPoint(RWS* rws, glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, int aimingPoint, double timeBetweenShots,
		double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap);

	// Поворот координат на заданный угол
	void RotateCoordinatesInCoordinateSystem(glm::dvec3 rotationAxis, double rotationAngle, double& xСoordinate, double& yСoordinate, double& zСoordinate);

	//TODO: функция ниже
	//void CalculateRawLeadPoint(glm::dvec3 targetPosition, glm::dvec3 targetVelocity, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap);

	glm::dvec3 const& GetLeadPoint() const;
	std::optional<glm::dvec3> const& GetLeadPoint3D() const;
	double const& GetETA() const;
	double const& GetETA3D() const;
	double const& GetTurretRotationTime() const;
	double const& GetRotationAngleXZ() const;

	glm::dvec3 movedPosition;
	double rotationTime;

	void SetTargetMovement(TargetMovement typeOfMovement);
	void SetTypeOfLead(TypeOfLead typeOfLead);
	TypeOfLead typeOfLead = TypeOfLead::withoutTracking;

	friend class RWS;
	friend class ShootingModel;

	friend class TestFCS;

private:
	// Точка упреждения считается исходя из данных о положении и скорости летательного аппарата
	// Есть 2 варианта расчета точки упреждения
	// 1. Прямолинейный - вариант при котором точка упреждения берется исходя из данных о скорости (и ускорения) 
	// и направления движения без учета маневров
	// 2. "Гипотетический" - вариант при котором учитывается маневр цели

	double FindETA(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, double distanceToTarget, std::map<double, double> estimatedTimeToArrivalMap);

	// Время встречи пули и БПЛА
	std::optional<double> FindETA3D(glm::dvec3 shootingPosition, glm::dvec3 targetPosition, glm::dvec3 velocity, ExternalBallisticsData& externalBallisticsData, ExternalBallistics& externalBallistics);
	
	// Угол разворота траекторной точки к ТУ в плоскости XZ (в горизонтальной плоскости по часовой стрелке -> отсюда определяется поворот турели в RWS)
	double CalculateRotationAngleXZ(Transform weaponSystemTransform, glm::dvec3 pointCoordinate3D, glm::dvec3 leadPoint3D);

	//Определение точки пересечения проекции внешней баллистики на плоскость XZ в ЛКС с окружностью радиусом distanceToLeadPoint
	// Значения X всегда положительные
	glm::dvec2 FindCircleCurveIntersection(glm::dvec3 shootingPosition, std::map<double, std::vector<InterpolatedTrajectoryParameters>>& interpolatedBallistics, glm::dvec3 leadPoint3D);

	struct LeadPointConsecutiveComponents;
	glm::dvec3 FindLeadPointWithConsecutiveComponents(LeadPointConsecutiveComponents& components, glm::dvec3& targetPosition, glm::dvec3& velocity, int& aimingPoint, double& timeBetweenShots, double& rotationTime)
	{
		return(targetPosition + velocity * (*eta3D * (components.includeBulletFlightTime) + (aimingPoint - 1) * timeBetweenShots * (components.includeTimeBetweenShots) + rotationTime * (components.includeTurretRotation)));
	}

	TargetMovement typeOfMovement = TargetMovement::rectilinear;
	double eta;
	glm::dvec3 leadPoint;

	std::optional<double> eta3D;
	std::optional<glm::dvec3> leadPoint3D;
	double rotationAngleXZ;

	struct LeadPointConsecutiveComponents
	{
		bool includeTurretRotation;
		bool includeBulletFlightTime;
		bool includeTimeBetweenShots;
	};

};