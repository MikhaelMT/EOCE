#include "Scenario.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <map>

#include "Database.h"
#include "Utilities.h"
#include "SmallArms.h"
#include "ShootingModel.h"
#include "ADSystem.h"
#include "FCS.h"
#include "OutputData.h"
#include "RWS.h"

#include "InitialData.h"
#include <omp.h>

#include <filesystem>


#include "ExternalBallistics.h"
#include <random>

void Scenario::StaticTarget(ADSPWeaponSystem weaponSystem, UAV uav, InitialData initialData)
{

	std::setlocale(LC_ALL, "Rus");

	std::map<std::pair<int, int>, double> resultsMap;


#pragma omp parallel for
	for (int index = 0; index < initialData.slantRangeC.size(); ++index) {
		{
			//Ультра плохой блок кода
			OutputData output;
			std::string filename = "Наклонная дальность - " + std::to_string(round(initialData.slantRangeC[index])) + ";" +
							" " + uav.GetName() + ";" +
							" патрон - " + weaponSystem.ammo.GetName() + ";"
							" оружие - " + weaponSystem.smallArms.GetName();

			if (std::filesystem::create_directory("../../../EOCE RESULTS/"))
			{
				output.writeColumnLabels("../../../EOCE RESULTS/" + filename);
			}

			else
			{
				output.writeColumnLabels("../../../EOCE RESULTS/" + filename);
			}
			//========================================================================
			

			glm::dvec3 sourcePosition = initialData.normalizedVectorAngle * static_cast<double>(initialData.slantRangeC[index]);
			uav.transform.linearVelocity = glm::dvec3(0.0, 0.0, 0.0);

			//Временный объект uav для корректной и независимой многопоточной работы
			UAV tempUAV = uav;

			glm::dvec3 lastUavPosition = glm::dvec3(0.0, 0.0, 0.0);
			double summaryFlightTime = 0;
			double startOfBurstTime = 0;
			//Не потокобезопасный код, присутствуют зависимые переменные
			//Цикл поочередной стрельбы по цели
			for (size_t burstId = 1; burstId <= initialData.GetBurstQuantity(); ++burstId) {
				{
					ShootingModel sm;
					if (burstId == 1) {
						//Ввод исходных данных
						tempUAV.transform.position = sourcePosition;
					}
					else {
						tempUAV.transform.position = lastUavPosition;
					}

					auto start = std::chrono::high_resolution_clock::now();

					sm.StartCalculationsMultipleBarrels(weaponSystem, tempUAV, initialData.burstLength, initialData.aimPoint, initialData.simulationCount, 1);

					auto stop = std::chrono::high_resolution_clock::now();
					auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
					std::cout << "Duration = " << duration << '\n';

					lastUavPosition = sm.lastUavPosition;
					resultsMap.insert({ std::make_pair(sourcePosition.x,sourcePosition.y), sm.GetResult() });
					std::cout << "BurstId = " << burstId << "_" << sourcePosition.x << " " << sourcePosition.y << " " << sm.GetResult() << '\n';
					summaryFlightTime += sm.GetFlightTime();

#pragma omp critical
					{
						
						output.burstNumber = burstId;
						output.hitsFrequency = sm.GetResult();
						output.slantFiringRange = glm::distance(tempUAV.transform.position, weaponSystem.transform.position);
						output.x = tempUAV.transform.position.x;
						output.y = tempUAV.transform.position.y;
						output.z = tempUAV.transform.position.z;
						output.xLead = sm.GetLeadPoint().x;
						output.yLead = sm.GetLeadPoint().y;
						output.zLead = sm.GetLeadPoint().z;
						output.flightTime = summaryFlightTime;


						

						if (std::filesystem::create_directory("../../../EOCE RESULTS/"))
						{
							output.writeData("../../../EOCE RESULTS/" + filename);
						}

						else
						{
							std::filesystem::create_directory("../../../EOCE RESULTS/");
							output.writeData("../../../EOCE RESULTS/" + filename);
						}

					}
				}
			}
		}
	}
}

void Scenario::NoseDive(ADSPWeaponSystem weaponSystem, UAV uav, InitialData initialData)
{
	std::setlocale(LC_ALL, "rus");

	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(20);
	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(90);

	weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-10);
	weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
	weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
	weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);
	weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(30);
	weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(60);

	std::map<std::pair<int, int>, double> resultsMap;
#pragma omp parallel for
	for (int initIndex = 0; initIndex < initialData.initVector.size(); ++initIndex)
	{
		{
			//Ультра плохой блок кода
			OutputData output;
			std::string filename = "R_" + std::to_string(initialData.initVector[initIndex].range) + ";" +
				"P_" + std::to_string(initialData.initVector[initIndex].parameter) + ";" +
				"H_" + std::to_string(initialData.initVector[initIndex].height) + ";" +
				"_" + uav.GetName() + ";" +
				"ammo_" + weaponSystem.ammo.GetName() + ";" +
				"SA_" + weaponSystem.smallArms.GetName() + ";" +
				"BL_" + std::to_string(initialData.burstLength);

			if (std::filesystem::create_directory("RESULTS/"))
			{
				output.writeColumnLabels("RESULTS/" + filename);
			}

			else
			{
				output.writeColumnLabels("RESULTS/" + filename);
			}
			//========================================================================

			//Временный объект uav для корректной и независимой многопоточной работы
			UAV tempUAV = uav;
			ADSPWeaponSystem tempWeaponSystem = weaponSystem;
			tempUAV.transform.linearVelocity = initialData.linearVelocity;
			//Начальная координата БПЛА при последующих выстрелах
			glm::dvec3 lastUavPosition = glm::dvec3(0.0, 0.0, 0.0);
			double summaryFlightTime = 0;
			double burstStartTime = 0;
			//Не потокобезопасный код, присутствуют зависимые переменные
			//Цикл поочередной стрельбы по цели
			for (size_t burstId = 1; burstId <= initialData.GetBurstQuantity(); ++burstId) {
				{

					ShootingModel sm;

					if (burstId == 1) {
						//Ввод исходных данных
						tempUAV.transform.position = glm::dvec3(initialData.initVector[initIndex].parameter, initialData.initVector[initIndex].height, initialData.initVector[initIndex].range);

						//Поворот бпла носом на установку (пикирование)
						glm::dvec3 uavNormalizedPos = glm::normalize(tempUAV.transform.position);
						glm::dvec3 uavOnEarthVector = glm::normalize(glm::dvec3(0, 0, tempUAV.transform.position.z));

						double rotateAngle = glm::orientedAngle(uavNormalizedPos, uavOnEarthVector, glm::dvec3(1.0, 0.0, 0.0));
						glm::dmat4 rotationMatrix = glm::rotate(glm::dmat4(1.0), -rotateAngle, glm::dvec3(1.0, 0.0, 0.0));

						tempUAV.RotateGeometry(rotationMatrix);
						tempUAV.transform.linearVelocity = glm::normalize(tempWeaponSystem.transform.position - tempUAV.transform.position) * glm::length(tempUAV.transform.linearVelocity);
					}
					else {
						tempUAV.transform.position = lastUavPosition;
					}

					bool CanShoot = glm::distance(tempUAV.transform.position, tempWeaponSystem.transform.position) <= tempWeaponSystem.ammo.GetMaxRange();
					if (!CanShoot) {
						//Если не можем стрелять по дальности, то пропускаем очереди
						continue;
					}

					//Добавляем работное время
					burstStartTime = initialData.workTime;
					sm.SetStartBurstTime(initialData.workTime);
					tempUAV.transform.position = tempUAV.transform.position + tempUAV.transform.linearVelocity * burstStartTime;

					
					if (tempUAV.transform.position.z <= 0)
					{
						break;
					}

					//Добавить разворот турели
					//Блок наведения турели на первую пулю в очереди
					double distanceToTarget = glm::distance(tempWeaponSystem.transform.position, tempUAV.transform.position);
					tempWeaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(&tempWeaponSystem.rws, tempWeaponSystem.transform.position, tempUAV.transform.position, tempUAV.transform.linearVelocity, initialData.aimPoint,
						tempWeaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, tempWeaponSystem.ammo.GetEstimatedTimeToArrivalMap());

					tempUAV.transform.position = tempWeaponSystem.fireControl.movedPosition;
					//-------------------------------------------------------------------------

					if (tempUAV.transform.position.z <= 0)
					{
						break;
					}

					auto start = std::chrono::high_resolution_clock::now();

					sm.StartCalculationsMultipleBarrels(tempWeaponSystem, tempUAV, initialData.burstLength, initialData.aimPoint, initialData.simulationCount, 1);

					auto stop = std::chrono::high_resolution_clock::now();
					auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
					std::cout << "Duration = " << duration << '\n';

					//Добавление начальных данных для следующей очереди
					summaryFlightTime += sm.GetEndBurstTime(tempWeaponSystem, initialData.burstLength) + tempWeaponSystem.fireControl.rotationTime;
					lastUavPosition = sm.lastUavPosition;
					if (tempWeaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::tracking && lastUavPosition.z > 0) {
						tempWeaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(&tempWeaponSystem.rws, tempWeaponSystem.transform.position, lastUavPosition, tempUAV.transform.linearVelocity, initialData.aimPoint,
							tempWeaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, tempWeaponSystem.ammo.GetEstimatedTimeToArrivalMap());
					}
					//-------------------------------------------------------------------------

					resultsMap.insert({ std::make_pair(initialData.initVector[initIndex].parameter, initialData.initVector[initIndex].height), sm.GetResult() });
					std::cout << "BurstId = " << burstId << "_" << initialData.initVector[initIndex].range << " "
						<< initialData.initVector[initIndex].height << " " << initialData.initVector[initIndex].parameter << " " << sm.GetResult() << '\n';

#pragma omp critical
					{
						//summaryFlightTime += sm.GetFlightTime();
						output.burstNumber = burstId;
						output.hitsFrequency = sm.GetResult();
						//Временный вектор, используемый для определения суммарной вероятности
						output.hitsFrequencyVector.push_back(sm.GetResult());
						output.summaryFrequency = output.CalculateSummaryFrequency();
						output.slantFiringRange = glm::distance(tempUAV.transform.position, weaponSystem.transform.position);
						output.x = tempUAV.transform.position.x;
						output.y = tempUAV.transform.position.y;
						output.z = tempUAV.transform.position.z;
						output.xLead = sm.GetLeadPoint().x;
						output.yLead = sm.GetLeadPoint().y;
						output.zLead = sm.GetLeadPoint().z;
						output.flightTime = summaryFlightTime;

						if (std::filesystem::create_directory("RESULTS/"))
						{
							output.writeData("RESULTS/" + filename);
						}

						else
						{
							output.writeData("RESULTS/" + filename);
						}
					}
				}
			}
		}
	}
}

void Scenario::FlyPast(ADSPWeaponSystem weaponSystem, UAV uav, InitialData initialData)
{
	std::setlocale(LC_ALL, "rus");

	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(20);
	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(320);

	weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-10);
	weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
	weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
	weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);
	weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(30);
	weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(60);

	std::map<std::pair<int, int>, double> resultsMap;
#pragma omp parallel for
	for (int initIndex = 0; initIndex < initialData.initVector.size(); ++initIndex)
	{
		{
			//Ультра плохой блок кода
			OutputData output;
			std::string filename = "R_" + std::to_string(initialData.initVector[initIndex].range) + ";" +
				"P_" + std::to_string(initialData.initVector[initIndex].parameter) + ";" +
				"H_" + std::to_string(initialData.initVector[initIndex].height) + ";" +
				"_" + uav.GetName() + ";" +
				"ammo_" + weaponSystem.ammo.GetName() + ";" +
				"SA_" + weaponSystem.smallArms.GetName() + ";" +
				"BL_" + std::to_string(initialData.burstLength);

			if (std::filesystem::create_directory("RESULTS/"))
			{
				output.writeColumnLabels("RESULTS/" + filename);
			}

			else
			{
				output.writeColumnLabels("RESULTS/" + filename);
			}
			//========================================================================

			//Временный объект uav для корректной и независимой многопоточной работы
			UAV tempUAV = uav;
			ADSPWeaponSystem tempWeaponSystem = weaponSystem;

			tempUAV.transform.linearVelocity = initialData.linearVelocity;
			glm::dvec3 lastUavPosition = glm::dvec3(0.0, 0.0, 0.0);
			double summaryFlightTime = 0;
			double burstStartTime = 0;
			//Не потокобезопасный код, присутствуют зависимые переменные
			//Цикл поочередной стрельбы по цели
			for (size_t burstId = 1; burstId <= initialData.GetBurstQuantity(); ++burstId) {
				{

					ShootingModel sm;

					if (burstId == 1) {
						//Ввод исходных данных
						tempUAV.transform.position = glm::dvec3(initialData.initVector[initIndex].parameter, initialData.initVector[initIndex].height, initialData.initVector[initIndex].range);
					}
					else {
						tempUAV.transform.position = lastUavPosition;
					}

					bool CanShoot = glm::distance(tempUAV.transform.position, tempWeaponSystem.transform.position) <= tempWeaponSystem.ammo.GetMaxRange();
					if (!CanShoot) {
						//Если не можем стрелять по дальности, то пропускаем очереди
						continue;
					}

					//Добавляем работное время
					burstStartTime = initialData.workTime;
					sm.SetStartBurstTime(initialData.workTime);
					tempUAV.transform.position = tempUAV.transform.position + tempUAV.transform.linearVelocity * burstStartTime;
					//-------------------------------------------------------------------------

					//Добавить разворот турели
					//Блок наведения турели на первую пулю в очереди
					double distanceToTarget = glm::distance(tempWeaponSystem.transform.position, tempUAV.transform.position);
					tempWeaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(&tempWeaponSystem.rws, tempWeaponSystem.transform.position, tempUAV.transform.position, tempUAV.transform.linearVelocity, initialData.aimPoint,
						tempWeaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, tempWeaponSystem.ammo.GetEstimatedTimeToArrivalMap());

					tempUAV.transform.position = tempWeaponSystem.fireControl.movedPosition;
					//-------------------------------------------------------------------------
					auto start = std::chrono::high_resolution_clock::now();

					sm.StartCalculationsMultipleBarrels(tempWeaponSystem, tempUAV, initialData.burstLength, initialData.aimPoint, initialData.simulationCount, 1);

					auto stop = std::chrono::high_resolution_clock::now();
					auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
					std::cout << "Duration = " << duration << '\n';

				

					//Добавление начальных данных для следующей очереди
					summaryFlightTime += sm.GetEndBurstTime(tempWeaponSystem, initialData.burstLength) + tempWeaponSystem.fireControl.rotationTime;
					lastUavPosition = sm.lastUavPosition;
					if (tempWeaponSystem.fireControl.typeOfLead == FireControlSystem::TypeOfLead::tracking && lastUavPosition.z>0) {
						tempWeaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(&tempWeaponSystem.rws, tempWeaponSystem.transform.position, lastUavPosition, tempUAV.transform.linearVelocity, initialData.aimPoint,
							tempWeaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, tempWeaponSystem.ammo.GetEstimatedTimeToArrivalMap());
					}
					//-------------------------------------------------------------------------

					resultsMap.insert({ std::make_pair(initialData.initVector[initIndex].parameter, initialData.initVector[initIndex].height), sm.GetResult() });
					std::cout << "BurstId = " << burstId << "_" << initialData.initVector[initIndex].range << " " << initialData.initVector[initIndex].height << " " << initialData.initVector[initIndex].parameter << " " << sm.GetResult() << '\n';

#pragma omp critical
					{
						//summaryFlightTime += sm.GetFlightTime();
						output.burstNumber = burstId;
						output.hitsFrequency = sm.GetResult();
						//Временный вектор, используемый для определения суммарной вероятности
						output.hitsFrequencyVector.push_back(sm.GetResult());
						output.summaryFrequency = output.CalculateSummaryFrequency();
						output.slantFiringRange = glm::distance(tempUAV.transform.position, tempWeaponSystem.transform.position);
						output.x = tempUAV.transform.position.x;
						output.y = tempUAV.transform.position.y;
						output.z = tempUAV.transform.position.z;
						output.xLead = sm.GetLeadPoint().x;
						output.yLead = sm.GetLeadPoint().y;
						output.zLead = sm.GetLeadPoint().z;
						output.flightTime = summaryFlightTime;

						if (std::filesystem::create_directory("RESULTS/"))
						{
							output.writeData("RESULTS/" + filename);
						}

						else
						{
							output.writeData("RESULTS/" + filename);
						}
					}
				}
			}
		}
	}
}

void Scenario::FlyPast3D(ADSPWeaponSystem& weaponSystem, UAV& uav, InitialData& initialData)
{
	std::map<std::pair<int, int>, double> resultsMap;

	ExternalBallistics externalBallistics;
	
	externalBallistics.Build2DTree(weaponSystem.externalBallisticsData.quadranglesCenterCloud, 128, 2);

#pragma omp parallel for
	for (int initIndex = 0; initIndex < initialData.initVector.size(); ++initIndex)
	{
		{
			//Ультра плохой блок кода
			OutputData output;
			std::string filename = 
				"R_"    + std::to_string(initialData.initVector[initIndex].range) + ";" +
				"P_"    + std::to_string(initialData.initVector[initIndex].parameter) + ";" +
				"H_"    + std::to_string(initialData.initVector[initIndex].height) + ";" +
				"_"     + uav.GetName() + ";" +
				"ammo_" + weaponSystem.ammo.GetName() + ";" +
				"SA_"   + weaponSystem.smallArms.GetName() + ";" +
				"BL_"   + std::to_string(initialData.burstLength);

			if (!std::filesystem::exists("RESULTS/")) 
			{
				if (!std::filesystem::create_directory("RESULTS/"))
				{
					std::cerr << "Results directory error " << std::endl;
				}
			}

			output.writeColumnLabels("RESULTS/" + filename);

			//Временные объекты для корректной и независимой многопоточной работы
			UAV tempUAV = uav;
			ADSPWeaponSystem tempWeaponSystem = weaponSystem;
			ExternalBallistics tempExternalBallistics = externalBallistics;

			tempUAV.transform.linearVelocity = initialData.linearVelocity;

			glm::dvec3 lastUavPosition = glm::dvec3(0.0, 0.0, 0.0);
			double summaryFlightTime = 0;

			//Не потокобезопасный код, присутствуют зависимые переменные
			//Цикл поочередной стрельбы по цели
			for (size_t burstId = 1; burstId <= initialData.GetBurstQuantity(); ++burstId) 
			{
				ShootingModel sm;

				//if (burstId == 1) 
				//{
				//	//Ввод исходных данных
				//	tempUAV.transform.position = glm::dvec3(initialData.initVector[initIndex].parameter, initialData.initVector[initIndex].height, initialData.initVector[initIndex].range);
				//}

				//else 
				//{
				//	tempUAV.transform.position = lastUavPosition;
				//}

				tempUAV.transform.position = glm::dvec3(initialData.initVector[initIndex].parameter, initialData.initVector[initIndex].height, initialData.initVector[initIndex].range);
				sm.StartCalculationsMultipleBarrels3D(tempWeaponSystem, tempExternalBallistics, tempUAV, initialData.burstLength, initialData.aimPoint, initialData.simulationCount, 1);

				resultsMap.insert({ std::make_pair(initialData.initVector[initIndex].parameter, initialData.initVector[initIndex].height), sm.GetResult() });
				std::cout << "BurstId = " << burstId << "_" << initialData.initVector[initIndex].range << " " << initialData.initVector[initIndex].height << " " << initialData.initVector[initIndex].parameter << " " << sm.GetResult() << '\n';

			}
		}
	}

}