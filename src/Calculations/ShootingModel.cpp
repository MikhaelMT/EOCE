#include "ShootingModel.h"
#include <cmath>
#include <random>
#include <iostream>
#include <iomanip>
#include <chrono>
#include <logger.h>
#include <omp.h>
#include <algorithm>
#include "CSVWriter.h"
#include "chrono"

//Very old
//Not using
void ShootingModel::StartCalculations(ADSPWeaponSystem weaponSystem, UAV uav, size_t burstLength, int aimingPoint, size_t simulationCount)
{
	
	UAV sourceUav = uav;
	Logger::writeLog("ShootingModel::StartCalculations is running", spdlog::level::info);

	for (size_t simulationId = 1; simulationId <= simulationCount; ++simulationId)
	{

		//Обновление исходных данных при каждой симуляции
		uav = sourceUav;

		double distanceToTarget = glm::distance(weaponSystem.transform.position, uav.transform.position);
		Logger::writeLog("DistanceToTarget: " +
			std::to_string(distanceToTarget) + " m",spdlog::level::info);
		if (simulationId == 1) {
			pointsOfImpact.reserve(simulationCount);

			if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::withoutTracking) {
				//Вычисление точки прицеливания
				weaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(weaponSystem.transform.position, uav.transform.position, uav.transform.linearVelocity, aimingPoint,
					weaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, weaponSystem.ammo.GetEstimatedTimeToArrivalMap());
				leadPoint = weaponSystem.fireControl.GetLeadPoint();
				Logger::writeLog("leadPoint:{ " +
					std::to_string(leadPoint.x) + ", " +
					std::to_string(leadPoint.y) + ", " +
					std::to_string(leadPoint.z) + " }", spdlog::level::info);
			}
			
		}

		double hitsInBurstCount = 0;
		glm::dvec2 aimingErrorPoint;
		glm::dvec2 distanceErrorPoint;


		for (int shotId = 1; shotId <= burstLength; ++shotId)
		{
			if (tempUavProjectionVector.size() < burstLength) {
				glm::dvec3 uavMovedPosition;
				//Модель БПЛА "начинает" движение на момент прилета первой пули из очереди
				if (shotId == 1) {
					double eta = weaponSystem.fireControl.GetETA();
					Logger::writeLog("ETA: " +
						std::to_string(eta) + " sec", spdlog::level::info);
					uavMovedPosition = uav.transform.position + uav.transform.linearVelocity * eta;
					flightTime += eta;
					Logger::writeLog("FlightTime: " + std::to_string(flightTime) + " sec", spdlog::level::info);
					Logger::writeLog("UAV moved to position:{ " + std::to_string(uavMovedPosition.x) + ", "
						+ std::to_string(uavMovedPosition.y) + ", "
						+ std::to_string(uavMovedPosition.z) + " }", spdlog::level::info);
				}
				else
				{
					uavMovedPosition = uav.transform.position + uav.transform.linearVelocity * weaponSystem.smallArms.GetTimeBetweenShots();
					flightTime += weaponSystem.smallArms.GetTimeBetweenShots();
					Logger::writeLog("FlightTime: " + std::to_string(flightTime) + " sec", spdlog::level::info);
					Logger::writeLog("UAV moved to position:{ " + std::to_string(uavMovedPosition.x) + ", "
						+ std::to_string(uavMovedPosition.y) + ", "
						+ std::to_string(uavMovedPosition.z) + " }", spdlog::level::info);
				}

				//Условие сопровождения цели
				if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::tracking) {
					leadPoint = uavMovedPosition;
					Logger::writeLog("Lead point updated: { " + std::to_string(uavMovedPosition.x) + ", "
						+ std::to_string(uavMovedPosition.y) + ", "
						+ std::to_string(uavMovedPosition.z) + " }", spdlog::level::info);
				}

				if (simulationId == 1) {
					uav.SetWorldPosition(uavMovedPosition);
					uav.UpdateGeometry();
					uav.ProjectionOnPosition(weaponSystem.transform.position, leadPoint);
					tempUavProjectionVector.push_back(uav.GetUavProjectionObjectGeometryProperties());
					tempLeadPoint.push_back(uav.projectedLeadPoint);
					tempDistanceToTarget.push_back(glm::distance(weaponSystem.transform.position, uav.transform.position));
				}
			}

			if (shotId == 1 && weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::withoutTracking) {

				//Нахождение координат точки от ошибки определения дальности
				//Координаты даны относительно нуля
				//Второй аргумент FindVerticalOffsetFromDistance - точность лазерного прицела-дальномера (+- 1 м)
				distanceErrorPoint = weaponSystem.rws.FindVerticalOffsetFromDistance(tempDistanceToTarget[shotId - 1], 2, weaponSystem.ammo.GetEstimatedAngleOfIncidenceMap());
				Logger::writeLog("Distance error point: " + std::to_string(distanceErrorPoint.x) + ", "
					+ std::to_string(distanceErrorPoint.y),spdlog::level::info);
				//Нахождение координат точки ошибки прицеливания в картинной плоскости
				//Координаты даны относительно нуля
				//Второй аргумент FindAimingPoint +- 1 МОА
				aimingErrorPoint = weaponSystem.rws.FindAimingPoint(tempDistanceToTarget[shotId-1], 2);
				Logger::writeLog("Aiming error point: " + std::to_string(aimingErrorPoint.x) + ", "
					+ std::to_string(aimingErrorPoint.y), spdlog::level::info);
			}
			else if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::tracking) {
				//Нахождение координат точки от ошибки определения дальности
				//Координаты даны относительно нуля
				//Второй аргумент FindVerticalOffsetFromDistance - точность лазерного прицела-дальномера (+- 1 м)
				distanceErrorPoint = weaponSystem.rws.FindVerticalOffsetFromDistance(tempDistanceToTarget[shotId - 1], 2, weaponSystem.ammo.GetEstimatedAngleOfIncidenceMap());
				Logger::writeLog("Distance error point: " + std::to_string(distanceErrorPoint.x) + ", "
					+ std::to_string(distanceErrorPoint.y), spdlog::level::info);
				//Нахождение координат точки ошибки прицеливания в картинной плоскости
				//Координаты даны относительно нуля
				//Второй аргумент FindAimingPoint +- 1 МОА
				aimingErrorPoint = weaponSystem.rws.FindAimingPoint(tempDistanceToTarget[shotId - 1], 2);
				Logger::writeLog("Aiming error point: " + std::to_string(aimingErrorPoint.x) + ", "
					+ std::to_string(aimingErrorPoint.y), spdlog::level::info);

			}


			glm::dvec2 aimingErrorPointCoordinates = aimingErrorPoint + glm::dvec2(tempLeadPoint[shotId-1]);
			Logger::writeLog("AimingErrorPointCoordinates:{ " + std::to_string(aimingErrorPointCoordinates.x) + ", " +
				std::to_string(aimingErrorPointCoordinates.y) + " }", spdlog::level::info);
			
			glm::dvec2 hitPoint = FindHitPoint(aimingErrorPointCoordinates, distanceErrorPoint, tempDistanceToTarget[shotId - 1], weaponSystem.ammo.GetMeasuresOfDispersionMap());
			Logger::writeLog("hitPoint:{ " + std::to_string(hitPoint.x) + ", " +
				std::to_string(hitPoint.y) + " }", spdlog::level::info);
			
			if (IsHitRegistration2D(tempUavProjectionVector[shotId-1], hitPoint)) ++hitsInBurstCount;
			Logger::writeLog("Hit registered for shot " + std::to_string(shotId), spdlog::level::info);
			
			if (lastUavPosition.x == 0.0 && lastUavPosition.y == 0.0 && shotId == burstLength) lastUavPosition = uav.transform.position;
			Logger::writeLog("LastUavPosition:{ " + std::to_string(lastUavPosition.x) + ", " +
				std::to_string(lastUavPosition.y) + ", " + 
				std::to_string(lastUavPosition.z) + " }", spdlog::level::info);
		}
		if (hitsInBurstCount != 0) ++hitCount;
	}
	hitsFrequency = static_cast<double>(hitCount) / static_cast<double>(simulationCount);
}

void ShootingModel::StartCalculationsMultipleBarrels(ADSPWeaponSystem weaponSystem, UAV uav, size_t burstLength, int aimingPoint, size_t simulationCount, size_t barrelCount)
{
	UAV sourceUav = uav;
	ADSPWeaponSystem sourceWeaponSystem = weaponSystem;
	
	Logger::writeLog("ShootingModel::StartCalculationsMultipleBarrels is running", spdlog::level::info);

	for (size_t simulationId = 1; simulationId <= simulationCount; ++simulationId)
	{
		
		//Обновление исходных данных при каждой симуляции
		uav = sourceUav;
		weaponSystem = sourceWeaponSystem;

		double distanceToTarget = glm::distance(weaponSystem.transform.position, uav.transform.position);

		if (simulationId == 1) {
			pointsOfImpact.reserve(simulationCount);

			if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::withoutTracking) {
				//Вычисление точки прицеливания
				weaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(weaponSystem.transform.position, uav.transform.position, uav.transform.linearVelocity, aimingPoint,
					weaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, weaponSystem.ammo.GetEstimatedTimeToArrivalMap());
				leadPoint = weaponSystem.fireControl.GetLeadPoint();
			}
		}

		double hitsInBurstCount = 0;
		glm::dvec2 aimingErrorPoint;
		glm::dvec2 distanceErrorPoint=glm::dvec2(0.0,0.0);


		for (int shotId = 1; shotId <= burstLength; ++shotId)
		{
			if (tempUavProjectionVector.size() < burstLength) {
				glm::dvec3 uavMovedPosition;
				//Модель БПЛА "начинает" движение на момент прилета первой пули из очереди
				if (shotId == 1) {
					//костыль для нахождения Eta
					weaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(weaponSystem.transform.position, uav.transform.position, uav.transform.linearVelocity, aimingPoint,
						weaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, weaponSystem.ammo.GetEstimatedTimeToArrivalMap());
					
					double eta = weaponSystem.fireControl.GetETA();
					uavMovedPosition = uav.transform.position + uav.transform.linearVelocity * eta;
					flightTime += eta;
				}
				else
				{
					uavMovedPosition = uav.transform.position + uav.transform.linearVelocity * weaponSystem.smallArms.GetTimeBetweenShots();
					flightTime += weaponSystem.smallArms.GetTimeBetweenShots();
				}

				//Условие сопровождения цели
				if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::tracking) {
					leadPoint = uavMovedPosition;
				}
				
				if (simulationId == 1) {
					uav.SetWorldPosition(uavMovedPosition);
					uav.UpdateGeometry();
					uav.ProjectionOnPosition(weaponSystem.transform.position, leadPoint);
					tempUavProjectionVector.push_back(uav.GetUavProjectionObjectGeometryProperties());
					tempLeadPoint.push_back(uav.projectedLeadPoint);
					tempDistanceToTarget.push_back(glm::distance(weaponSystem.transform.position, uav.transform.position));

				}

			}

			if (shotId == 1 && weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::withoutTracking) {

				//Нахождение координат точки от ошибки определения дальности
				//Координаты даны относительно нуля
				//Второй аргумент FindVerticalOffsetFromDistance - точность лазерного прицела-дальномера (+- 1 м)
				distanceErrorPoint = weaponSystem.rws.FindVerticalOffsetFromDistance(tempDistanceToTarget[shotId - 1], 6, weaponSystem.ammo.GetEstimatedAngleOfIncidenceMap());

				//Нахождение координат точки ошибки прицеливания в картинной плоскости
				//Координаты даны относительно нуля
				//Второй аргумент FindAimingPoint +- 1 МОА
				aimingErrorPoint = weaponSystem.rws.FindAimingPoint(tempDistanceToTarget[shotId - 1], 2);
			}
			//with tracking
			if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::tracking) {
				//Нахождение координат точки от ошибки определения дальности
				//Координаты даны относительно нуля
				//Второй аргумент FindVerticalOffsetFromDistance - точность лазерного прицела-дальномера (+- 1 м)
				distanceErrorPoint = weaponSystem.rws.FindVerticalOffsetFromDistance(tempDistanceToTarget[shotId - 1], 6, weaponSystem.ammo.GetEstimatedAngleOfIncidenceMap());

				//Нахождение координат точки ошибки прицеливания в картинной плоскости
				//Координаты даны относительно нуля
				//Второй аргумент FindAimingPoint +- 1 МОА
				aimingErrorPoint = weaponSystem.rws.FindAimingPoint(tempDistanceToTarget[shotId - 1], 2);
			}

			glm::dvec2 aimingErrorPointCoordinates = aimingErrorPoint + glm::dvec2(tempLeadPoint[shotId - 1]);

			std::vector<glm::dvec2> hitPointsVector;
			for (int barrelId = 1; barrelId <= barrelCount; ++barrelId) {
				glm::dvec2 hitPoint = FindHitPoint(aimingErrorPointCoordinates, distanceErrorPoint, tempDistanceToTarget[shotId - 1], weaponSystem.ammo.GetMeasuresOfDispersionMap());
				//glm::dvec2 hitPoint = FindHitPoint(glm::dvec2(tempLeadPoint[shotId-1]), glm::dvec2(0.0,0.0), tempDistanceToTarget[shotId - 1], weaponSystem.ammo.GetMeasuresOfDispersionMap());
				hitPointsVector.push_back(hitPoint);
			}
						
			if (IsHitRegistration2D(tempUavProjectionVector[shotId - 1], hitPointsVector)) ++hitsInBurstCount;
			//if (lastUavPosition.x == 0.0 && lastUavPosition.y == 0.0 && shotId == burstLength) lastUavPosition = uav.transform.position;
		}
		if (hitsInBurstCount != 0) ++hitCount;
	}
	if (lastUavPosition.x == 0.0 && lastUavPosition.y == 0.0) lastUavPosition = uav.transform.position + uav.transform.linearVelocity * GetEndBurstTime(weaponSystem, burstLength);
	hitsFrequency = static_cast<double>(hitCount) / static_cast<double>(simulationCount);
}

void ShootingModel::StartCalculationsMultipleBarrels3D(ADSPWeaponSystem& weaponSystem, ExternalBallistics& externalBallistics, UAV& uav, size_t burstLength, int aimingPoint, size_t simulationCount, size_t barrelCount)
{
	UAV sourceUav = uav;
	ADSPWeaponSystem sourceWeaponSystem = weaponSystem;
	ExternalBallistics sourceExternalBallistics = externalBallistics;

	for (size_t simulationId = 1; simulationId <= simulationCount; ++simulationId)
	{
		//Вектор всех параметров всех зарандомленных выстрелов ("куча")
		std::vector<std::vector<InterpolatedTrajectoryParameters>> ballisticsOfScatteredShotVector;

		//Обновление исходных данных при каждой симуляции
		uav = sourceUav;
		weaponSystem = sourceWeaponSystem;
		externalBallistics = sourceExternalBallistics;
		
		pointsOfImpact.reserve(simulationCount);

		//Вектор положений БПЛА в момент прилета "идеальноЙ" пули в точку
		std::vector<UAV> uavVector;

		//Положение БПЛА в момент начала выстрела
		glm::dvec3 uavMovedPosition;
		
		//Положение БПЛА в момент прилета "идеальной" пули
		glm::dvec3 uavPositionForBullet;

		//Время, прошедшее от смещения БПЛА из начального положения uav.transform.position
		double globalTime = 0;

		glm::dvec3 lastTargetPosition;

		//Тип сопровождения цели - без сопровождения
		if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::withoutTracking)
		{
			//Вычисление мнимого стартового положения БПЛА из-за ошибки прицеливания и определения дальности до БПЛА средствами ДУБМ
			//Хардкод МОА прицела и ошибки дальномера
			glm::dvec3 imaginaryTargetPosition = weaponSystem.rws.FindImaginaryTargetPosition(weaponSystem.transform.position, uav.transform.position, 2, 2);

			//Вычисление точки упреждения + параметры "идеальной" внешней баллистики для данной точки
			weaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint3D(weaponSystem.rws, weaponSystem.transform, imaginaryTargetPosition, uav.transform.linearVelocity, aimingPoint,
				weaponSystem.smallArms.GetTimeBetweenShots(), weaponSystem.externalBallisticsData, externalBallistics, weaponSystem.fireControl.typeOfLead, std::nullopt);

			auto idealBulletFlightTime = externalBallistics.GetBulletFlightTime();

			//Проверка, что ТУ существует
			if (weaponSystem.fireControl.GetLeadPoint3D())
			{
				//Если ТУ есть, то турель разворачивается и принимает новое текущее значение weaponSystem.rws.rwsCurrentPosition
				leadPoint3D = *weaponSystem.fireControl.GetLeadPoint3D();

				//Положение БПЛА в момент окончания разворота турели в ТУ
				uavMovedPosition = uav.transform.position + weaponSystem.fireControl.GetTurretRotationTime() * uav.transform.linearVelocity;

				//Пули вылетают сразу же после разворота турели с разницей timeBetweenShots
				//"Движение" БПЛА и разворот турели начинаются сразу же, одновременно (нет учета никаких задержек для прицеливания, измерения дальности и прочего)
				for (size_t shotId = 1; shotId <= burstLength; ++shotId)
				{
					//Рандомим отклонение 
					auto ballisticsOfScatteredShot = RandomShotsDispersion(weaponSystem.externalBallisticsData, externalBallistics, weaponSystem.ammo.GetMeasuresOfDispersionMap());

					//Смотрим, сколько времени прошло от "старта" БПЛА
					globalTime = weaponSystem.fireControl.GetTurretRotationTime() + weaponSystem.smallArms.GetTimeBetweenShots() * (shotId - 1);

					for (auto& trajectoryParameters : ballisticsOfScatteredShot.begin()->second)
					{
						trajectoryParameters.timeOfFlight += globalTime;
					}

					BallisticsFromLocalToGlobal(ballisticsOfScatteredShot, weaponSystem.transform);

					ballisticsOfScatteredShotVector.push_back(ballisticsOfScatteredShot.begin()->second);

					//Смотрим, куда сдвинулся БПЛА в момент прилета "идеальной" точки очереди
					uav.SetWorldPosition(uav.transform.position + uav.transform.linearVelocity * (weaponSystem.fireControl.GetTurretRotationTime() + weaponSystem.smallArms.GetTimeBetweenShots() * (shotId - 1) + idealBulletFlightTime));
					uavVector.push_back(uav);
				}
			}

			else
			{
				//Если ТУ нет, то турель пока не разворачивается никак. Направление ствола такое же, как было задано в исходных данных
				leadPoint3D = std::nullopt;
				lastTargetPosition = globalTime * uav.transform.position;
			}
		}

		//Тип сопровождения цели - c сопровождением
		if (weaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::tracking)
		{
			//Суть сопровождения - определили мнимое положение БПЛА, посчитали ТУ с учетом времени полета одной единственной пули в очереди и времени разворота турели
			//Развернули турель, стрельнули, мгновенно еще раз определили мнимое положение БПЛА, посчитали новую ТУ с учетом времени полета одной пули, разворота турели и перезарядки пушки
			//Повторяем цикл, пока не закончатся пули в очереди

			aimingPoint = 1;

			// Зафиксировали стартовое положение БПЛА
			uavMovedPosition = uav.transform.position;

			for (size_t shotId = 1; shotId <= burstLength; ++shotId)
			{ 
				//auto start = std::chrono::high_resolution_clock::now();

				// Определили мнимое положение БПЛА
				glm::dvec3 imaginaryTargetPosition = weaponSystem.rws.FindImaginaryTargetPosition(weaponSystem.transform.position, uavMovedPosition, 2, 2);

				weaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint3D(weaponSystem.rws, weaponSystem.transform, imaginaryTargetPosition, uav.transform.linearVelocity, aimingPoint,
				weaponSystem.smallArms.GetTimeBetweenShots(), weaponSystem.externalBallisticsData, externalBallistics, weaponSystem.fireControl.typeOfLead, shotId);

				/*auto stop = std::chrono::high_resolution_clock::now();
				auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
				std::cout << "Find ideal trajectory = " << duration << '\n';*/

				if (weaponSystem.fireControl.GetLeadPoint3D())
				{
					if (shotId == 1)
					{
						uavMovedPosition = uavMovedPosition + weaponSystem.fireControl.GetTurretRotationTime() * uav.transform.linearVelocity;

						//Смотрим, сколько времени прошло от "старта" БПЛА
						globalTime += weaponSystem.fireControl.GetTurretRotationTime();

						uavPositionForBullet = uavMovedPosition + uav.transform.linearVelocity * externalBallistics.GetBulletFlightTime();
						uav.SetWorldPosition(uavPositionForBullet);
						uavVector.push_back(uav);
					}

					else
					{
						//Если выстрел не первый, то в редких случаях может быть ситуация, когда автоматика оружия отрабатывает дольше, чем идет разворот турели (оооочень маловероятно, но все же предусмотрим это)

						if (weaponSystem.fireControl.GetTurretRotationTime() >= weaponSystem.smallArms.GetTimeBetweenShots())
						{
							uavMovedPosition = uavMovedPosition + weaponSystem.fireControl.GetTurretRotationTime() * uav.transform.linearVelocity;

							globalTime += weaponSystem.fireControl.GetTurretRotationTime();

							uavPositionForBullet = uavMovedPosition + uav.transform.linearVelocity * externalBallistics.GetBulletFlightTime();
							uav.SetWorldPosition(uavPositionForBullet);
							uavVector.push_back(uav);
						}

						else
						{
							uavMovedPosition = uavMovedPosition + weaponSystem.smallArms.GetTimeBetweenShots() * uav.transform.linearVelocity;

							globalTime += weaponSystem.smallArms.GetTimeBetweenShots();

							uavPositionForBullet = uavMovedPosition + uav.transform.linearVelocity * externalBallistics.GetBulletFlightTime();
							uav.SetWorldPosition(uavPositionForBullet);
							uavVector.push_back(uav);
						}
					}

				/*	auto start = std::chrono::high_resolution_clock::now();*/

					//Рандомим отклонение 
					auto ballisticsOfScatteredShot = RandomShotsDispersion(weaponSystem.externalBallisticsData, externalBallistics, weaponSystem.ammo.GetMeasuresOfDispersionMap());

					for (auto& trajectoryParameters : ballisticsOfScatteredShot.begin()->second)
					{
						trajectoryParameters.timeOfFlight += globalTime;
					}

					//Переводим координаты внешней баллистики в глобальную СК
					BallisticsFromLocalToGlobal(ballisticsOfScatteredShot, weaponSystem.transform);

					/*auto stop = std::chrono::high_resolution_clock::now();
					auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
					std::cout << "Rand hit in global = " << duration << '\n';*/

					ballisticsOfScatteredShotVector.push_back(ballisticsOfScatteredShot.begin()->second);
					
					/*struct interpolatedtrajectoryparameters;

						size_t shot_number = 1;

						std::string path = "interpolatedtrajectory " + std::to_string(shot_number) + " shot_number" + ".txt";

						std::ofstream file;
						file.open(path, std::ofstream::app);

						for (auto& trajectoryParameters : ballisticsOfScatteredShot.begin()->second)
						{
							file << trajectoryParameters.x << " " << trajectoryParameters.y << " " << trajectoryParameters.z << std::endl;
						}

						file.close();

						std::string path2 = "uav " + std::to_string(shot_number) + " shot_number" + ".txt";

						std::ofstream file2;
						file2.open(path2, std::ofstream::app);

						
						file2 << uavPositionForBullet.x << " " << uavPositionForBullet.y << " " << uavPositionForBullet.z << std::endl;
						
						file2.close();*/
				}

				else
				{
					leadPoint3D = std::nullopt;
					
					lastTargetPosition = globalTime * uav.transform.position;

					break;
				}
			}
		}

		if (!ballisticsOfScatteredShotVector.empty())
		{
			/*auto start = std::chrono::high_resolution_clock::now();*/

			if (IsHitRegistration3D(ballisticsOfScatteredShotVector, uavVector))
			{
				++destroyedCount3D;
			}

			/*auto stop = std::chrono::high_resolution_clock::now();
			auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
			std::cout << "HitRegistration3D = " << duration << '\n';*/
		}
	}

	frequencyOfDestruction = destroyedCount3D / simulationCount;
}

double ShootingModel::FindDistanceOfTargetProjectionXZ(glm::dvec3 antiDroneSystemPosition, glm::dvec3 targetPosition)
{
	return (sqrt(pow((targetPosition.x - antiDroneSystemPosition.x), 2) + pow((targetPosition.z - antiDroneSystemPosition.z), 2)));
}

glm::dvec2 ShootingModel::FindHitPoint(glm::dvec2 aimingPoint, glm::dvec2 distanceErrorPoint, double distanceOfTarget, const std::map<double, MeasuresOfDispersion>& measuresOfDispersionMap)
{
	
	Logger::writeLog("ShootingModel::FindHitPoint is running", spdlog::level::info);

	if (distanceErrorPoint.x != 0)
	{
		throw std::logic_error("Error. Range distance error gives the coordinate along the X axis");
	}

	if (distance.empty()) {
		for (auto iterator = measuresOfDispersionMap.begin(); iterator != measuresOfDispersionMap.end(); iterator++)
		{
			distance.push_back(iterator->first);
			dispersionHorizontal.push_back(iterator->second.dispersionHorizontal);
			dispersionVertical.push_back(iterator->second.dispersionVertical);
		}
	}

	else
	{
		for (auto iterator = measuresOfDispersionMap.begin(); iterator != measuresOfDispersionMap.end(); iterator++)
		{
			size_t index = std::distance(measuresOfDispersionMap.begin(), iterator);
			distance[index] = iterator->first;
			dispersionHorizontal[index]=iterator->second.dispersionHorizontal;
			dispersionVertical[index]=iterator->second.dispersionVertical;
		}
	}

	// Сердцевинные полосы, соответствующие дистанции от установки до цели (получены через аппроксимацию известных значений для известных дистанций)
	dispersionHorizontalForTargetDistance = interpol.Interpol(distance, dispersionHorizontal, distanceOfTarget, 4);
	dispersionVerticalForTargetDistance   = interpol.Interpol(distance, dispersionVertical, distanceOfTarget, 4);

	// При дистанциях < 20 м рассеивание по расчетам может выйти 0 или даже уйти в минус (по логике интерполяции)
	// Обычно на практике даже на ближних дистанциях есть какое-никакое рассеивание
	// Примем, что рассеивание не может быть меньше 1 см

	if (dispersionHorizontalForTargetDistance < 0.01)
	{
		dispersionHorizontalForTargetDistance = 0.01;
	}

	if (dispersionVerticalForTargetDistance < 0.01)
	{
		dispersionVerticalForTargetDistance = 0.01;
	}

	// Среднеквадратические отклонения (сигма) для нормального закона распределения ( из формул - sigma = 1.48/3.06 * Св(Cб) )
	sigmaX = 1.48 / 3.06 * dispersionHorizontalForTargetDistance;
	sigmaY = 1.48 / 3.06 * dispersionVerticalForTargetDistance;

	std::random_device random;
	//Случайная выборка при повторном запуске программы
	//std::mt19937 generation(random);
	
	//Одинаковая выборка при повторном запуске программы
	std::mt19937 generation(std::rand());
	 
	// Определение координат точек прилета снарядов в картинной плоскости относительно геометрического центра
	std::normal_distribution<double> distributionX(0, sigmaX);
	std::normal_distribution<double> distributionY(0, sigmaY);

	// Определение координат точек прилета снарядов в картинной плоскости относительно смещенной точки прицеливания
	hitPointCoordinates = glm::dvec2((distributionX(generation) + distanceErrorPoint.x + aimingPoint.x), (distributionY(generation) + distanceErrorPoint.y + aimingPoint.y));
	return hitPointCoordinates;
}

std::map <double, std::pair<double, double>> ShootingModel::FindHitPoint100M3D(const std::map<double, MeasuresOfDispersion>& measuresOfDispersionMap)
{
	double distance;
	Logger::writeLog("ShootingModel::FindHitPoint100M3D is running", spdlog::level::info);
	// Ищем в таблице с характеристиками рассеивания значения, сооветствующие дистанции 100 м (либо дистанции, близкой к 100 м)
	for (auto iterator = measuresOfDispersionMap.begin(); iterator != measuresOfDispersionMap.end(); iterator++)
	{

		if (iterator->first >= 100)
		{
			distance = iterator->first;
			dispersionHorizontal100M = measuresOfDispersionMap.at(iterator->first).dispersionHorizontal;
			dispersionVertical100M = measuresOfDispersionMap.at(iterator->first).dispersionVertical;
			break;
		}

		else
		{
			continue;
		}
	}

	// Среднеквадратические отклонения (сигма) для нормального закона распределения ( из формул - sigma = 1.48/3.06 * Св(Cб) )
	sigmaX = 1.48 / 3.06 * dispersionHorizontal100M;
	sigmaY = 1.48 / 3.06 * dispersionVertical100M;

	std::random_device random;
	//Случайная выборка при повторном запуске программы
	//std::mt19937 generation(random);

	//Одинаковая выборка при повторном запуске программы
	std::mt19937 generation(std::rand());

	// Определение координат точек прилета снарядов относительно геометрического центра
	std::normal_distribution<double> distributionX(0, sigmaX);
	std::normal_distribution<double> distributionY(0, sigmaY);

	// Определение координат точек прилета снарядов относительно смещенной точки прицеливания
	std::map <double, std::pair<double, double>> hitPointCoordinates;
	hitPointCoordinates.insert(std::make_pair(distance, std::make_pair(distributionX(generation), distributionY(generation))));
	auto lastPair = std::prev(hitPointCoordinates.end());
	return hitPointCoordinates;
}

bool ShootingModel::IsHitRegistration2D(std::vector<ObjectGeometry::Triangle>& uavProjection, glm::dvec2& hitPoint)
{
	for (auto& i : uavProjection) {
		if (PointInTriangle(glm::dvec3(hitPoint, 0), i.vertex1, i.vertex2, i.vertex3)) {
			pointsOfImpact.push_back(hitPoint);
			return true;
		}
	}
	return false;
}

bool ShootingModel::IsHitRegistration2D(std::vector<ObjectGeometry::Triangle>& uavProjection, std::vector<glm::dvec2>& hitPoint)
{

	bool hitDetected = false; // Флаг для отслеживания попадания
#pragma omp parallel
	{
		std::vector<glm::dvec2> localPointsOfImpact; // Локальный вектор для хранения попаданий в потоке
#pragma omp for
		for (int i = 0; i < uavProjection.size(); ++i) {
			const auto& triangle = uavProjection[i];

			for (const auto& hitPointElem : hitPoint) {
				glm::dvec3 hitPoint3D(hitPointElem, 0); // Создание точки удара

				if (PointInTriangle(hitPoint3D, triangle.vertex1, triangle.vertex2, triangle.vertex3)) {
					localPointsOfImpact.push_back(hitPointElem);
					hitDetected = true; // Установите флаг попадания
				}
			}
		}

		// Критическая секция для добавления попаданий в общий вектор
#pragma omp critical
		{
			pointsOfImpact.insert(pointsOfImpact.end(), localPointsOfImpact.begin(), localPointsOfImpact.end());
		}
	}

	return hitDetected; //Возвращаем, был ли найден удар
}

bool ShootingModel::IsHitRegistration3D(std::vector<std::vector<InterpolatedTrajectoryParameters>> externalBallisticsData, std::vector<UAV> uavVector)
{
	return IsDestroyed(FindHitTriangles(externalBallisticsData, uavVector));
}

///Используется Watertight Ray/Triangle Intersection
bool ShootingModel::LineSegmentTriangleIntersection3D(glm::dvec3& firstPointLine, glm::dvec3& secondPointLine, ObjectGeometry::Triangle& triangle)
{
	glm::dvec3 edge1 = triangle.vertex2 - triangle.vertex1;
	glm::dvec3 edge2 = triangle.vertex3 - triangle.vertex1;
	glm::dvec3 rayDir = secondPointLine - firstPointLine;

	glm::dvec3 h = glm::cross(rayDir, edge2);
	double a = glm::dot(edge1, h);

	if (std::abs(a) < 1e-12) return false;

	double f = 1.0 / a;
	glm::dvec3 s = firstPointLine - triangle.vertex1;
	double u = f * glm::dot(s, h);

	if (u < -1e-12 || u > 1.0 + 1e-12) return false;

	glm::dvec3 q = glm::cross(s, edge1);
	double v = f * glm::dot(rayDir, q);

	if (v < -1e-12 || u + v > 1.0 + 1e-12) return false;

	double t = f * glm::dot(edge2, q);

	if (t < 0.0 || t > 1.0) return false;

	//outIntersection = firstPointLine + rayDir * t;
	return true;
}

std::pair<ObjectGeometry::Attributes::Module, size_t> ShootingModel::NumberOfHitsForDefeat(ObjectGeometry::Attributes::Module module)
{
	switch (module)
	{
	case ObjectGeometry::Attributes::Module::NotDefined:
		return std::make_pair(ObjectGeometry::Attributes::Module::NotDefined, 4);
		break;
	case ObjectGeometry::Attributes::Module::Frame:
		return std::make_pair(ObjectGeometry::Attributes::Module::Frame, 12);
		break;
	case ObjectGeometry::Attributes::Module::FrameCritical:
		return std::make_pair(ObjectGeometry::Attributes::Module::FrameCritical, 2);
		break;
	case ObjectGeometry::Attributes::Module::Engine:
		return std::make_pair(ObjectGeometry::Attributes::Module::Engine, 2);
		break;
	case ObjectGeometry::Attributes::Module::Rotor:
		return std::make_pair(ObjectGeometry::Attributes::Module::Rotor, 4);
		break;
	case ObjectGeometry::Attributes::Module::Battery:
		return std::make_pair(ObjectGeometry::Attributes::Module::Battery, 2);
		break;
	case ObjectGeometry::Attributes::Module::Receiver:
		return std::make_pair(ObjectGeometry::Attributes::Module::Receiver, 2);
		break;
	case ObjectGeometry::Attributes::Module::Transmitter:
		return std::make_pair(ObjectGeometry::Attributes::Module::Transmitter, 2);
		break;
	case ObjectGeometry::Attributes::Module::Controller:
		return std::make_pair(ObjectGeometry::Attributes::Module::Controller, 2);
		break;
	default:
		return std::make_pair(ObjectGeometry::Attributes::Module::NotDefined, 2);
		break;
	}
	return std::make_pair(ObjectGeometry::Attributes::Module::NotDefined, 2);
}

std::vector<ObjectGeometry::Triangle> ShootingModel::FindHitTriangles(std::vector<std::vector<InterpolatedTrajectoryParameters>> externalBallisticsData, std::vector<UAV> uavVector)
{
	std::vector<ObjectGeometry::Triangle> hitTriangles{};

	for (size_t bulletNumber = 0; bulletNumber < externalBallisticsData.size(); ++bulletNumber) {
		for (size_t index = 0; index < externalBallisticsData[bulletNumber].size() - 1; ++index) {
			glm::dvec3 lineStart;
			lineStart.x = externalBallisticsData[bulletNumber][index].x;
			lineStart.y = externalBallisticsData[bulletNumber][index].y;
			lineStart.z = externalBallisticsData[bulletNumber][index].z;
			glm::dvec3 lineEnd;
			lineEnd.x = externalBallisticsData[bulletNumber][index + 1].x;
			lineEnd.y = externalBallisticsData[bulletNumber][index + 1].y;
			lineEnd.z = externalBallisticsData[bulletNumber][index + 1].z;

			if (IsSegmentInAABBOrIntersect(lineStart, lineEnd, uavVector[bulletNumber].GetAABB())) {
				for (auto& uavGeometryElem : uavVector[bulletNumber].GetUavWorldObjectGeometry()) {
					if (LineSegmentTriangleIntersection3D(lineStart, lineEnd, uavGeometryElem)) {
						hitTriangles.push_back(uavGeometryElem);
					}
				}
			}
		}
	}
	return hitTriangles;
}

bool ShootingModel::IsSegmentInAABBOrIntersect(const glm::dvec3& lineStart, const glm::dvec3& lineEnd, AABB aabb)
{
	glm::dvec3 boxCenterPoint = (aabb.vertexMin + aabb.vertexMax) * 0.5; // Box center-point
	glm::dvec3 e = aabb.vertexMax - boxCenterPoint; // Box halflength extents
	glm::dvec3 m = (lineStart + lineEnd) * 0.5; // Segment midpoint
	glm::dvec3 d = lineEnd - m; // Segment halflength vector
	m = m - boxCenterPoint; // Translate box and segment to origin
	// Try world coordinate axes as separating axes
	float adx = std::abs(d.x);
	if (std::abs(m.x) > e.x + adx) return false;
	float ady = std::abs(d.y);
	if (std::abs(m.y) > e.y + ady) return false;
	float adz = std::abs(d.z);
	if (std::abs(m.z) > e.z + adz) return false;
	// Add in an epsilon term to counteract arithmetic errors when segment is
	// (near) parallel to a coordinate axis (see text for detail)
	adx += std::numeric_limits<double>::epsilon(); ady += std::numeric_limits<double>::epsilon(); adz += std::numeric_limits<double>::epsilon();

	// Try cross products of segment direction vector with coordinate axes
	if (std::abs(m.y * d.z - m.z * d.y) > e.y * adz + e.z * ady) return false;
	if (std::abs(m.z * d.x - m.x * d.z) > e.x * adz + e.z * adx) return false;
	if (std::abs(m.x * d.y - m.y * d.x) > e.x * ady + e.y * adx) return false;
	// No separating axis found; segment must be overlapping AABB
	return true;
}

bool ShootingModel::IsDestroyed(std::vector<ObjectGeometry::Triangle> hitTrianglesVec)
{
	size_t notDefinedHits=0;
	size_t frameHits=0;
	size_t frameCritHits=0;
	size_t engineHits=0;
	size_t rotorHits=0;
	size_t batteryHits=0;
	size_t receiverHits=0;
	size_t transmitterHits=0;
	size_t controllerHits=0;

	for (const ObjectGeometry::Triangle& hitTriangle : hitTrianglesVec) {
		switch (hitTriangle.extra.module)
		{
		case ObjectGeometry::Attributes::Module::NotDefined:
			notDefinedHits++;
			break;
		case ObjectGeometry::Attributes::Module::Frame:
			frameHits++;
			break;
		case ObjectGeometry::Attributes::Module::FrameCritical:
			frameCritHits++;
			break;
		case ObjectGeometry::Attributes::Module::Engine:
			engineHits++;
			break;
		case ObjectGeometry::Attributes::Module::Rotor:
			rotorHits++;
			break;
		case ObjectGeometry::Attributes::Module::Battery:
			batteryHits++;
			break;
		case ObjectGeometry::Attributes::Module::Receiver:
			receiverHits++;
			break;
		case ObjectGeometry::Attributes::Module::Transmitter:
			transmitterHits++;
			break;
		case ObjectGeometry::Attributes::Module::Controller:
			controllerHits++;
			break;
		default:
			break;
		}
	}

	size_t reqNotDefinedHits = NumberOfHitsForDefeat(Attributes::Module::NotDefined).second;
	size_t reqFrameHits = NumberOfHitsForDefeat(Attributes::Module::Frame).second;
	size_t reqFrameCritHits = NumberOfHitsForDefeat(Attributes::Module::FrameCritical).second;
	size_t reqEngineHits = NumberOfHitsForDefeat(Attributes::Module::Engine).second;
	size_t reqRotorHits = NumberOfHitsForDefeat(Attributes::Module::Rotor).second;
	size_t reqBatteryHits = NumberOfHitsForDefeat(Attributes::Module::Battery).second;
	size_t reqReceiverHits = NumberOfHitsForDefeat(Attributes::Module::Receiver).second;
	size_t reqTransmitterHits = NumberOfHitsForDefeat(Attributes::Module::Transmitter).second;
	size_t reqControllerHits = NumberOfHitsForDefeat(Attributes::Module::Controller).second;

	if (notDefinedHits >= reqNotDefinedHits) return true;
	if (frameHits >= reqFrameHits) return true;
	if (frameCritHits >= reqFrameCritHits) return true;
	if (engineHits >= reqEngineHits) return true;
	if (rotorHits >= reqRotorHits) return true;
	if (batteryHits >= reqBatteryHits) return true;
	if (receiverHits >= reqReceiverHits) return true;
	if (transmitterHits >= reqTransmitterHits) return true;
	if (controllerHits >= reqControllerHits) return true;

	return false;
}

bool ShootingModel::GetIntersectionPoint(const glm::dvec3& lineStart, const glm::dvec3& lineEnd,
	const glm::dvec3& planePoint, const glm::dvec3& planeNormal,glm::dvec3& outIntersectionPoint) 
{
	//Рассчет направление луча
	glm::dvec3 lineDir = lineEnd - lineStart;
	//Вычисление знаменателя, который отражает
	//степень параллельности луча относительно плоскости.
	float denom = glm::dot(planeNormal, lineDir);

	if (std::abs(denom) > 1e-6) { // Проверяем, чтобы прямая не была параллельна плоскости
		glm::dvec3 diff = planePoint - lineStart;
		//Параметр t соответствует точке пересечения луча с плоскостью
		double t = glm::dot(diff, planeNormal) / denom;
		//Проверка попадания t В диапазон [0,1](пересечение луча с отрезком)
		if (t >= 0 && t <= 1) { 
			outIntersectionPoint = lineStart + t * lineDir;
			return true; 
		}
	}

	return false; // Не удалось найти пересечение
}

void ShootingModel::SetStartBurstTime(double startTime)
{
	this->burstStartTime = startTime;
}

double ShootingModel::GetResult()
{
	return hitsFrequency;
}

double ShootingModel::GetFlightTime()
{
	return flightTime;
}

double ShootingModel::GetTurretTime()
{
	return turretTime;
}

glm::dvec3 ShootingModel::GetLeadPoint()
{
	return leadPoint;
}

std::optional<glm::dvec3>  ShootingModel::GetLeadPoint3D()
{
	return leadPoint3D;
}

double ShootingModel::GetEndBurstTime(ADSPWeaponSystem weaponSystem, size_t burstLength)
{
	return burstStartTime + burstLength * weaponSystem.smallArms.GetTimeBetweenShots();
}

double ShootingModel::GetAndCalculateEndBurstTime(ADSPWeaponSystem weaponSystem, size_t burstLength)
{
	return burstEndTime = burstStartTime + burstLength * weaponSystem.smallArms.GetTimeBetweenShots();
}

void ShootingModel::ResultsToCsv(std::map<size_t, double> resultsMap)
{



}

double ShootingModel::Sign(glm::dvec3 p1, glm::dvec3 p2, glm::dvec3 p3)
{
	return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
}

bool ShootingModel::PointInTriangle(glm::dvec3 hitPoint, glm::dvec3 p1, glm::dvec3 p2, glm::dvec3 p3)
{
	double d1, d2, d3;
	bool has_neg, has_pos;

	d1 = Sign(hitPoint, p1, p2);
	d2 = Sign(hitPoint, p2, p3);
	d3 = Sign(hitPoint, p3, p1);

	has_neg = (d1 < 0) || (d2 < 0) || (d3 < 0);
	has_pos = (d1 > 0) || (d2 > 0) || (d3 > 0);

	// Точка попала в вершину треугольника (попадание засчитано)
	if (hitPoint == p1 || hitPoint == p2 || hitPoint == p3)
	{
		return true;
	}

	return !(has_neg && has_pos);
}

std::map<double, std::vector<InterpolatedTrajectoryParameters>> ShootingModel::RandomShotsDispersion(ExternalBallisticsData& externalBallisticsData, ExternalBallistics& externalBallistics, const std::map<double, MeasuresOfDispersion>& measuresOfDispersionMap)
{
	FireControlSystem FCS;

	//Изначально нет времени прилета пули в точку
	std::optional<double> flightTimeToPoint = std::nullopt;
	
	//Так как все считается в локальных координатах
	glm::dvec3 shootingPosition(0.0, 0.0, 0.0);

	//Координаты отклоненной пули в локальной СК на расстоянии ~100 м
	glm::dvec3 dispersionShot;

	//Координаты пули в плоскости внешней баллистики (2D)
	glm::dvec2 pointCoordinates2D;

	//Координаты пули в горизонтальной плоскости в локальной СК
	glm::dvec2 coordinateXZ;

	std::map<double, std::vector<InterpolatedTrajectoryParameters>> ballisticsOfScatteredShots;

	while (!flightTimeToPoint.has_value())
	{
		// Зарандомленные параметры отклоненной пули (по значениям Cв х Cб)
		auto dispersionParameters = FindHitPoint100M3D(measuresOfDispersionMap);

		// Ищем на идеальной траектории точку, для которой расстояние от позиции стрельбы соотвествует расстоянию, на котором измеряется рассеивание
		auto pointOnTrajectoryForDispersion = FindPointOnTrajectoryForDispersion(externalBallisticsData.idealInterpolatedBallistics, dispersionParameters.begin()->first);

		// Нормаль к ортогональной плоскости
		glm::dvec3 normal = glm::normalize(pointOnTrajectoryForDispersion);

		// Вспомогательный вектор
		glm::dvec3 temp = glm::abs(normal.y) < 0.999 ? glm::dvec3(0, 1, 0) : glm::dvec3(1, 0, 0);

		// Первый ортогональный вектор плоскости (горизонтальный)
		glm::dvec3 firstOrthogonalVector = glm::normalize(glm::cross(normal, temp));

		// Второй ортогональный вектор плоскости (вертикальный)
		glm::dvec3 secondOrthogonalVector = -glm::normalize(glm::cross(normal, firstOrthogonalVector));

		// Координаты отклоненной точки на расстоянии, на котором определяется рассеивание выстрелов в локальной СК
		dispersionShot = pointOnTrajectoryForDispersion + dispersionParameters.begin()->second.first * firstOrthogonalVector + dispersionParameters.begin()->second.second * secondOrthogonalVector;

		ShootingModel magnitude;

		// Находим координаты точки в плоскости внешней баллистики (2D)
		pointCoordinates2D = { magnitude.FindDistanceOfTargetProjectionXZ(shootingPosition, dispersionShot),  dispersionShot.y };

		// Время прилета отклоненной пули в точку
		flightTimeToPoint = externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D);
		
		if (!flightTimeToPoint.has_value())
		{
			continue;
		}

		//Обновляем данные
		ballisticsOfScatteredShots = externalBallistics.FindInterpolatedTrajectoryParams(externalBallisticsData.externalBallisticsMap);

		//Проецируем точку на траекторию баллистики в плоскости XZ
		coordinateXZ = FCS.FindCircleCurveIntersection(shootingPosition, ballisticsOfScatteredShots, dispersionShot);

		//Обновляем данные по внешней баллистике с учетом смещения пули по Z от деривации
		pointCoordinates2D.x = coordinateXZ.x;

		//Находим время прилета точки
		flightTimeToPoint = externalBallistics.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates2D);

		if (!flightTimeToPoint.has_value())
		{
			continue;
		}

		//Обновляем данные по внешней баллистике
		ballisticsOfScatteredShots = externalBallistics.FindInterpolatedTrajectoryParams(externalBallisticsData.externalBallisticsMap);
	}

	// Угол разворота искомой точки shotDispersion относительно локальной оси X по часовой стрелке
	auto localDispersionShotAngle = -glm::degrees(glm::orientedAngle(glm::dvec3(1, 0, 0), glm::normalize(glm::dvec3(dispersionShot.x, 0, dispersionShot.z)), glm::dvec3(0, 1, 0)));

	if (localDispersionShotAngle < 0)
	{
		localDispersionShotAngle = 360 - (-localDispersionShotAngle);
	}

	// Угол точки прилета пули в локальной системе установки относительно оси X по часовой стрелке
	auto localArrivalPointAngle = -glm::degrees(glm::orientedAngle(glm::dvec3(1, 0, 0), glm::normalize(glm::dvec3(pointCoordinates2D.x, 0, coordinateXZ.y)), glm::dvec3(0, 1, 0)));

	if (localArrivalPointAngle < 0)
	{
		localArrivalPointAngle = 360 - (-localArrivalPointAngle);
	}

	// Угол разворота координат внешней баллистики в локальной системе относительно оси X по часовой стрелке
	double rotationAngleXZ;

	if (localArrivalPointAngle > localDispersionShotAngle)
	{
		rotationAngleXZ = 360 - localArrivalPointAngle + localDispersionShotAngle;
	}

	else
	{
		rotationAngleXZ = localDispersionShotAngle - localArrivalPointAngle;
	}

	for (auto& coordinates : ballisticsOfScatteredShots.begin()->second)
	{
		//Развернули данные по внешней баллистике на найденный горизонтальный угол
		FCS.RotateCoordinatesInCoordinateSystem(glm::dvec3(0, 1, 0), rotationAngleXZ, coordinates.x, coordinates.y, coordinates.z);
	}

	return ballisticsOfScatteredShots;
}

glm::dvec3 ShootingModel::FindPointOnTrajectoryForDispersion(std::map<double, std::vector<InterpolatedTrajectoryParameters>>& interpolatedTrajectoryParameters, double dispersionDistance)
{
	for (size_t index = 1; index < interpolatedTrajectoryParameters.begin()->second.size(); ++index) 
	{

		double previousDistance = glm::distance(glm::dvec3(interpolatedTrajectoryParameters.begin()->second[0].x, interpolatedTrajectoryParameters.begin()->second[0].y, interpolatedTrajectoryParameters.begin()->second[0].z), 
			                      glm::dvec3(interpolatedTrajectoryParameters.begin()->second[index-1].x, interpolatedTrajectoryParameters.begin()->second[index - 1].y, interpolatedTrajectoryParameters.begin()->second[index - 1].z));
		
		double currentDistance = glm::distance(glm::dvec3(interpolatedTrajectoryParameters.begin()->second[0].x, interpolatedTrajectoryParameters.begin()->second[0].y, interpolatedTrajectoryParameters.begin()->second[0].z),
			                     glm::dvec3(interpolatedTrajectoryParameters.begin()->second[index].x, interpolatedTrajectoryParameters.begin()->second[index].y, interpolatedTrajectoryParameters.begin()->second[index].z));

		if (previousDistance <= dispersionDistance && currentDistance >= dispersionDistance)
		{
			//Линейная интерполяция
			return glm::mix(glm::dvec3(interpolatedTrajectoryParameters.begin()->second[index - 1].x, interpolatedTrajectoryParameters.begin()->second[index - 1].y, interpolatedTrajectoryParameters.begin()->second[index - 1].z), 
				            glm::dvec3(interpolatedTrajectoryParameters.begin()->second[index].x, interpolatedTrajectoryParameters.begin()->second[index].y, interpolatedTrajectoryParameters.begin()->second[index].z), 
				            (dispersionDistance - previousDistance) / (currentDistance - previousDistance));
		}
	}
}

void ShootingModel::BallisticsFromLocalToGlobal(std::map<double, std::vector<InterpolatedTrajectoryParameters>>& ballistics, Transform weaponSystemTransform)
{
	for (auto& trajectoryParameters : ballistics.begin()->second)
	{
		glm::dvec3 coordinates(trajectoryParameters.x, trajectoryParameters.y, trajectoryParameters.z);

		coordinates = glm::conjugate(weaponSystemTransform.quaternion) * coordinates + weaponSystemTransform.position;

		trajectoryParameters.x = coordinates.x;
		trajectoryParameters.y = coordinates.y;
		trajectoryParameters.z = coordinates.z;
	}
}

double ShootingModel::GetResult3D()
{
	return frequencyOfDestruction;
}