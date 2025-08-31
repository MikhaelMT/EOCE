#pragma once


#include <gtest/gtest.h>
#include "ShootingModel.h"
#include "Ammo.h"
#include "SplittingIntoIntervals.h"
#include "Geometry.h"
#include "BallisticsParse.h"

#include <gmock/gmock.h>

#include <filesystem>
#include <random>
#include <fstream>
#include "chrono"

class TestDistanceOfTargetProjectionXZ
{
public:
	double CallFindDistanceOfTargetProjectionXZ(glm::dvec3 antiDroneSystemPosition, glm::dvec3 targetPosition)
	{
		ShootingModel distanceOfTargetProjectionXZ;
		return distanceOfTargetProjectionXZ.FindDistanceOfTargetProjectionXZ(antiDroneSystemPosition, targetPosition);
	}
};

class TestPointInTriangle
{
public:
	double CallPointInTriangle(glm::dvec3 hitPoint, glm::dvec3 p1, glm::dvec3 p2, glm::dvec3 p3)
	{
		ShootingModel pointInTriangle;
		return pointInTriangle.PointInTriangle(hitPoint, p1, p2, p3);
	}
};

enum Coordinate {X, Y};

class TestFindHitPoint
{
public:

	// Функция для определения, является ли распределение нормальным
	// Считается, то распределение нормальное, если существует вершина "колокола" с максимальным числом значений
	// По левую и правую сторону от вершины число значений убывает
	// В три диапазона значений (max - 1; max; max + 1) входит больше 60% значений (всего диапазонов 10)
	bool IsDistributionNormal(glm::dvec2 aimingPoint, glm::dvec2 distanceErrorPoint, double distanceOfTarget, std::map<double, MeasuresOfDispersion> measuresOfDispersionMap, Coordinate coordinate)
	{
		std::vector<double> hitPoint;

		std::vector<double> numberOfValuesInRange;

		bool isDistribution;

		ShootingModel normalDistribution;

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			switch (coordinate) 
			{
			case (X):
			{
				hitPoint.push_back(normalDistribution.FindHitPoint(aimingPoint, distanceErrorPoint, distanceOfTarget, measuresOfDispersionMap).x);
			}
			break;

			case(Y):
			{
				hitPoint.push_back(normalDistribution.FindHitPoint(aimingPoint, distanceErrorPoint, distanceOfTarget, measuresOfDispersionMap).y);
			}
			break;
			}
		}

		std::vector<double> intervals = valuesInInterval.DivideInterval(*std::min_element(hitPoint.begin(), hitPoint.end()), *std::max_element(hitPoint.begin(), hitPoint.end()), 10);

		for (int range = 0; range < 10; range++)
		{
			std::vector<std::pair<double, double>> ranges = { {intervals[range], intervals[range + 1]} };
			numberOfValuesInRange.push_back(valuesInInterval.CountInRanges(hitPoint, ranges));
		}

		auto maxValue = std::max_element(numberOfValuesInRange.begin(), numberOfValuesInRange.end());
		auto minValue = std::min_element(numberOfValuesInRange.begin(), numberOfValuesInRange.end());
		int indexMaxValue = std::distance(numberOfValuesInRange.begin(), maxValue);

		// Описание визуального отображения нормального распределения
		for (int iterator = 0; iterator < (numberOfValuesInRange.size() - 1); iterator++)
		{
			if (iterator < indexMaxValue)
			{
				if (numberOfValuesInRange[iterator] <= numberOfValuesInRange[iterator + 1])
				{
					isDistribution = true;
				}

				else
				{
					return isDistribution = false;
				}
			}

			if (iterator > indexMaxValue)
			{
				if (numberOfValuesInRange[iterator] >= numberOfValuesInRange[iterator + 1])
				{
					isDistribution = true;
				}

				else
				{
					return isDistribution = false;
				}
			}

			else
			{
				continue;
			}
		}

		if ((numberOfValuesInRange[indexMaxValue] + numberOfValuesInRange[indexMaxValue - 1] + numberOfValuesInRange[indexMaxValue + 1]) >= 6000)
		{
			isDistribution = true;
		}

		else
		{
			return isDistribution = false;
		}

		return isDistribution;
	}

	// Функция для определения, лежат ли 50% точек попадания в заданных диапазонах прямоугольника Св х Сб
	bool IsHitPointRangesCorrect(glm::dvec2 aimingPoint, glm::dvec2 distanceErrorPoint, double distanceOfTarget, std::map<double, MeasuresOfDispersion> measuresOfDispersionMap, Coordinate coordinate)
	{
		std::vector<double> hitPoint;
		bool correctRange;
		std::vector<double> numberOfValuesInRange;

		bool isHitPointRangesCorrect;

		ShootingModel hitPointCoordinates;
		
		for (int iterator = 0; iterator < 10000; iterator++)
		{
			switch (coordinate)
			{
			case (X):
			{
				hitPoint.push_back((hitPointCoordinates.FindHitPoint(aimingPoint, distanceErrorPoint, distanceOfTarget, measuresOfDispersionMap).x - distanceErrorPoint.x - aimingPoint.x));
			}
			break;

			case(Y):
			{
				hitPoint.push_back((hitPointCoordinates.FindHitPoint(aimingPoint, distanceErrorPoint, distanceOfTarget, measuresOfDispersionMap).y - distanceErrorPoint.y - aimingPoint.y));
			}
			break;
			}
		}

		std::sort(hitPoint.begin(), hitPoint.end());

		switch (coordinate)
		{
		case(X):
		{
			if (((hitPoint[1500] >= -(hitPointCoordinates.dispersionHorizontalForTargetDistance/2 + hitPointCoordinates.dispersionHorizontalForTargetDistance/2 * 0.05))  &&
				 (hitPoint[1500] <= -(hitPointCoordinates.dispersionHorizontalForTargetDistance/2 - hitPointCoordinates.dispersionHorizontalForTargetDistance/2 * 0.05))) &&
				((hitPoint[8500] >=  (hitPointCoordinates.dispersionHorizontalForTargetDistance/2 - hitPointCoordinates.dispersionHorizontalForTargetDistance/2 * 0.05))  &&
				 (hitPoint[8500] <=  (hitPointCoordinates.dispersionHorizontalForTargetDistance/2 + hitPointCoordinates.dispersionHorizontalForTargetDistance/2 * 0.05))) )
			{
				isHitPointRangesCorrect = true;
			}

			else
			{
				return isHitPointRangesCorrect = false;
				break;
			}
		}
		break;

		case(Y):
		{
			if (((hitPoint[1500] >= -(hitPointCoordinates.dispersionVerticalForTargetDistance/2 + hitPointCoordinates.dispersionVerticalForTargetDistance/2 * 0.05))  &&
				 (hitPoint[1500] <= -(hitPointCoordinates.dispersionVerticalForTargetDistance/2 - hitPointCoordinates.dispersionVerticalForTargetDistance/2 * 0.05))) &&
				((hitPoint[8500] >=  (hitPointCoordinates.dispersionVerticalForTargetDistance/2 - hitPointCoordinates.dispersionVerticalForTargetDistance/2 * 0.05))  &&
				 (hitPoint[8500] <=  (hitPointCoordinates.dispersionVerticalForTargetDistance/2 + hitPointCoordinates.dispersionVerticalForTargetDistance/2 * 0.05))))
			{
				isHitPointRangesCorrect = true;
			}

			else
			{
				return isHitPointRangesCorrect = false;
				break;
			}
		}
		break;

		}

		return isHitPointRangesCorrect;
	}

private:

	Values​​InInterval valuesInInterval;

};

class TestFindHitPoint100M
{
public:

	bool IsDistributionNormal(glm::dvec2 aimingPoint, std::map<double, MeasuresOfDispersion> measuresOfDispersionMap, Coordinate coordinate)
	{
		std::vector<double> hitPoint;

		std::vector<double> numberOfValuesInRange;

		bool isDistribution;

		ShootingModel normalDistribution;

		normalDistribution.FindHitPoint100M3D(measuresOfDispersionMap);

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			switch (coordinate)
			{
			case (X):
			{
				hitPoint.push_back(normalDistribution.FindHitPoint100M3D(measuresOfDispersionMap).begin()->second.first);
			}
			break;

			case(Y):
			{
				hitPoint.push_back(normalDistribution.FindHitPoint100M3D(measuresOfDispersionMap).begin()->second.second);
			}
			break;
			}
		}

		std::vector<double> intervals = valuesInInterval.DivideInterval(*std::min_element(hitPoint.begin(), hitPoint.end()), *std::max_element(hitPoint.begin(), hitPoint.end()), 10);

		for (int range = 0; range < 10; range++)
		{
			std::vector<std::pair<double, double>> ranges = { {intervals[range], intervals[range + 1]} };
			numberOfValuesInRange.push_back(valuesInInterval.CountInRanges(hitPoint, ranges));
		}

		auto maxValue = std::max_element(numberOfValuesInRange.begin(), numberOfValuesInRange.end());
		auto minValue = std::min_element(numberOfValuesInRange.begin(), numberOfValuesInRange.end());
		int indexMaxValue = std::distance(numberOfValuesInRange.begin(), maxValue);

		// Описание визуального отображения нормального распределения
		for (int iterator = 0; iterator < (numberOfValuesInRange.size() - 1); iterator++)
		{
			if (iterator < indexMaxValue)
			{
				if (numberOfValuesInRange[iterator] <= numberOfValuesInRange[iterator + 1])
				{
					isDistribution = true;
				}

				else
				{
					return isDistribution = false;
				}
			}

			if (iterator > indexMaxValue)
			{
				if (numberOfValuesInRange[iterator] >= numberOfValuesInRange[iterator + 1])
				{
					isDistribution = true;
				}

				else
				{
					return isDistribution = false;
				}
			}

			else
			{
				continue;
			}
		}

		if ((numberOfValuesInRange[indexMaxValue] + numberOfValuesInRange[indexMaxValue - 1] + numberOfValuesInRange[indexMaxValue + 1]) >= 6000)
		{
			isDistribution = true;
		}

		else
		{
			return isDistribution = false;
		}

		return isDistribution;
	}

	bool IsHitPointRangesCorrect(glm::dvec2 aimingPoint, std::map<double, MeasuresOfDispersion> measuresOfDispersionMap, Coordinate coordinate)
	{
		std::vector<double> hitPoint;

		bool correctRange;

		std::vector<double> numberOfValuesInRange;

		bool isHitPointRangesCorrect;

		ShootingModel hitPointCoordinates;

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			switch (coordinate)
			{
			case (X):
			{
				hitPoint.push_back((hitPointCoordinates.FindHitPoint100M3D(measuresOfDispersionMap).begin()->second.first - aimingPoint.x));
			}
			break;

			case(Y):
			{
				hitPoint.push_back((hitPointCoordinates.FindHitPoint100M3D(measuresOfDispersionMap).begin()->second.second - aimingPoint.y));
			}
			break;
			}
		}

		std::sort(hitPoint.begin(), hitPoint.end());

		switch (coordinate)
		{
		case(X):
		{
			if (((hitPoint[1500] >= -(hitPointCoordinates.dispersionHorizontal100M / 2 + hitPointCoordinates.dispersionHorizontal100M / 2 * 0.05))  &&
				 (hitPoint[1500] <= -(hitPointCoordinates.dispersionHorizontal100M / 2 - hitPointCoordinates.dispersionHorizontal100M / 2 * 0.05))) &&
				((hitPoint[8500] >=  (hitPointCoordinates.dispersionHorizontal100M / 2 - hitPointCoordinates.dispersionHorizontal100M / 2 * 0.05))  &&
				 (hitPoint[8500] <=  (hitPointCoordinates.dispersionHorizontal100M / 2 + hitPointCoordinates.dispersionHorizontal100M / 2 * 0.05))))
			{
				isHitPointRangesCorrect = true;
			}

			else
			{
				return isHitPointRangesCorrect = false;
				break;
			}
		}
		break;

		case(Y):
		{
			if (((hitPoint[1500] >= -(hitPointCoordinates.dispersionVertical100M / 2 + hitPointCoordinates.dispersionVertical100M / 2 * 0.05))  &&
				 (hitPoint[1500] <= -(hitPointCoordinates.dispersionVertical100M / 2 - hitPointCoordinates.dispersionVertical100M / 2 * 0.05))) &&
				((hitPoint[8500] >=  (hitPointCoordinates.dispersionVertical100M / 2 - hitPointCoordinates.dispersionVertical100M / 2 * 0.05))  &&
				 (hitPoint[8500] <=  (hitPointCoordinates.dispersionVertical100M / 2 + hitPointCoordinates.dispersionVertical100M / 2 * 0.05))))
			{
				isHitPointRangesCorrect = true;
			}

			else
			{
				return isHitPointRangesCorrect = false;
				break;
			}
		}
		break;

		}

		return isHitPointRangesCorrect;
	}

private:

	Values​​InInterval valuesInInterval;

};

class TestShootingModel : public ::testing::Test {

protected:

	ExternalBallistics externalBallistics;

	void GetData()
	{
		//Создание псевдотаблиц с баллистикой
		for (int number = 1; number < 10; ++number)
		{

			std::vector<ExternalBallisticsParameters> externalBallisticsVector;

			std::filesystem::path currentFilePath = __FILE__;
			std::filesystem::path currentDirection = currentFilePath.parent_path();
			std::filesystem::path filePath = currentDirection / "Pseudo tables" / (std::to_string(number) + ".txt");

			std::ifstream inputFile(filePath);

			if (!inputFile.is_open()) { // Проверяем, удалось ли открыть файл
				std::cerr << "not open" << std::endl;
			}

			double x;
			double y;
			double z;
			int i = 0;
			int j = 0;
			int index = 0;

			while (inputFile >> x >> y >> z)
			{
				static ExternalBallisticsParameters externalBallisticsParameters;
				externalBallisticsParameters.timeOfFlight = i;
				externalBallisticsParameters.x = x;
				externalBallisticsParameters.y = y;
				externalBallisticsParameters.z = z;

				externalBallisticsParameters.bulletSpeed = 950 - j;

				static std::random_device rd;
				static std::mt19937 gen(std::rand());
				std::uniform_real_distribution<> distrib(-5, 5);

				if (i == 0 && number == 1) {
					externalBallisticsParameters.trajectoryInclinationAngle = 10.18;
				}

				else if (i == 0 && number == 2) {
					externalBallisticsParameters.trajectoryInclinationAngle = 2.53;
				}

				else if (i == 0 && number == 3) {
					externalBallisticsParameters.trajectoryInclinationAngle = 30.28;
				}

				else if (i == 0 && number == 4) {
					externalBallisticsParameters.trajectoryInclinationAngle = 23.15;
				}

				else if (i == 0 && number == 5) {
					externalBallisticsParameters.trajectoryInclinationAngle = 17.19;
				}

				else if (i == 0 && number == 6) {
					externalBallisticsParameters.trajectoryInclinationAngle = 34.44;
				}

				else if (i == 0 && number == 7) {
					externalBallisticsParameters.trajectoryInclinationAngle = 43.26;
				}

				else if (i == 0 && number == 8) {
					externalBallisticsParameters.trajectoryInclinationAngle = 64.52;
				}

				else if (i == 0 && number == 9) {
					externalBallisticsParameters.trajectoryInclinationAngle = 83.8;
				}

				else {
					externalBallisticsParameters.trajectoryInclinationAngle = distrib(gen);
				}

				externalBallisticsParameters.angularVelocityX = 1;
				externalBallisticsParameters.angularVelocityY = 1;
				externalBallisticsParameters.angularVelocityZ = 1;
				externalBallisticsParameters.delta_1 = 1;
				externalBallisticsParameters.delta_2 = 1;
				externalBallisticsParameters.delta_3 = 1;
				externalBallisticsParameters.deviationAngle = distrib(gen);

				externalBallisticsVector.push_back(externalBallisticsParameters);

				i++;
				j += 10;
				index++;

			}

			//Добавили и отсортировали траектории
			externalBallisticsMap.insert(std::make_pair(externalBallisticsVector[0].trajectoryInclinationAngle, externalBallisticsVector));
		}

		double centerCoordinateX;
		double centerCoordinateY;

		size_t firstIndex;
		size_t secondIndex;

		auto iterator = externalBallisticsMap.begin();

		while (iterator != --externalBallisticsMap.end())
		{
			auto nextIterator = std::next(iterator);

			firstIndex = 0;

			while (firstIndex != (iterator->second.size() - 1) && firstIndex != (nextIterator->second.size() - 1))
			{
				secondIndex = firstIndex + 1;

				centerCoordinateX = (iterator->second[firstIndex].x + iterator->second[secondIndex].x + nextIterator->second[firstIndex].x + nextIterator->second[secondIndex].x) / 4;
				centerCoordinateY = (iterator->second[firstIndex].y + iterator->second[secondIndex].y + nextIterator->second[firstIndex].y + nextIterator->second[secondIndex].y) / 4;

				quadranglesCenterCloud.coordinates.push_back(std::make_pair(centerCoordinateX, centerCoordinateY));
				quadranglesCenterCloud.throwAngles.push_back(std::make_pair(iterator->first, nextIterator->first));
				quadranglesCenterCloud.indices.push_back(std::make_pair(firstIndex, secondIndex));

				++firstIndex;
			}
			++iterator;
		}

		externalBallisticsData.externalBallisticsMap = externalBallisticsMap;
		externalBallisticsData.quadranglesCenterCloud = quadranglesCenterCloud;
	}

	/*struct InterpolatedTrajectoryParameters;

	std::string path = "InterpolatedTrajectory.txt";

	std::ofstream file;
	file.open(path, std::ofstream::app);

	for (size_t index = 0; index != interpolatedBallistics.begin()->second.size(); ++index)
	{
		file << interpolatedBallistics.begin()->second[index].x << " " << interpolatedBallistics.begin()->second[index].y << " " << interpolatedBallistics.begin()->second[index].z << std::endl;
	}

	file.close();*/


	void testStartCalculationsMultipleBarrels3D_1()
	{
		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		///////////Исходные данные////////////

		weaponSystem.transform.position = glm::dvec3(-200.0, -40.0, 0.0);
		//Поворот локальной системы на 60 градусов по часовой стрелке
		weaponSystem.transform.RotationToQuat(-135, weaponSystem.transform.localAxisY);
		weaponSystem.externalBallisticsData = externalBallisticsData;
		weaponSystem.smallArms.SetRateOfFire(800);

		uav.transform.position = glm::dvec3(-10, 200, -200);
		uav.transform.linearVelocity = glm::dvec3(10, 5, 0);
		
		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);

		
		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(200);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(-120);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(120);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(53.133);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(30);


		weaponSystem.ammo.InsertMeasuresOfDispersion(0, 0.0001*100, 0.0001*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.1224*100, 0.1224*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.2448*100, 0.2448*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(300, 0.3672*100, 0.3672*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(400, 0.4896*100, 0.4896*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(500, 0.612*100, 0.612*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(600, 0.7344*100, 0.7344*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(700, 0.8874*100, 0.8568*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(800, 1.0404*100, 0.9792*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(900, 1.1934*100, 1.1016*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(1000, 1.377*100, 1.2546*100, 0, 0);

		/*weaponSystem.ammo.InsertMeasuresOfDispersion(0, 0.0001, 0.0001, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.1224, 0.1224, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.2448, 0.2448, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(300, 0.3672, 0.3672, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(400, 0.4896, 0.4896, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(500, 0.612, 0.612, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(600, 0.7344, 0.7344, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(700, 0.8874, 0.8568, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(800, 1.0404, 0.9792, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(900, 1.1934, 1.1016, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(1000, 1.377, 1.2546 , 0, 0);*/

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1;
		size_t barrelCount = 1;

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);

		EXPECT_TRUE(SM.GetLeadPoint3D().has_value());

	}

	void testStartCalculationsMultipleBarrels3D_2()
	{
		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		///////////Исходные данные////////////

		weaponSystem.transform.position = glm::dvec3(-200.0, -40.0, 0.0);
		//Поворот локальной системы на 60 градусов по часовой стрелке
		weaponSystem.transform.RotationToQuat(-135, weaponSystem.transform.localAxisY);
		weaponSystem.externalBallisticsData = externalBallisticsData;
		weaponSystem.smallArms.SetRateOfFire(800);

		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(200);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(-120);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(120);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(53.133);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(30);

		uav.transform.position = glm::dvec3(-500, 300, 120);
		uav.transform.linearVelocity = glm::dvec3(2000, 0, -1000);

		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1;
		size_t barrelCount = 1;

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);

		EXPECT_TRUE(!SM.GetLeadPoint3D().has_value());

	}

	void testStartCalculationsMultipleBarrels3D_3()
	{
		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		///////////Исходные данные////////////
		
		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(200);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(-15);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(15);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(0);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(0);

		weaponSystem.transform.position = glm::dvec3(-200.0, -40.0, 0.0);
		//Поворот локальной системы на 60 градусов по часовой стрелке
		weaponSystem.transform.RotationToQuat(-135, weaponSystem.transform.localAxisY);
		weaponSystem.externalBallisticsData = externalBallisticsData;
		weaponSystem.smallArms.SetRateOfFire(800);

		uav.transform.position = glm::dvec3(120, 300, -500);
		uav.transform.linearVelocity = glm::dvec3(20, 0, -10);

		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1;
		size_t barrelCount = 1;

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);

		EXPECT_TRUE(!SM.GetLeadPoint3D().has_value());

	}


	void testStartCalculationsMultipleBarrels3D_4()
	{
		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		///////////Исходные данные////////////
		
		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(200);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(-120);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(120);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(10);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(10);

		weaponSystem.transform.position = glm::dvec3(-200.0, -40.0, 0.0);
		//Поворот локальной системы на 60 градусов по часовой стрелке
		weaponSystem.transform.RotationToQuat(-135, weaponSystem.transform.localAxisY);
		weaponSystem.externalBallisticsData = externalBallisticsData;
		weaponSystem.smallArms.SetRateOfFire(800);

		uav.transform.position = glm::dvec3(100, 300, -200);
		uav.transform.linearVelocity = glm::dvec3(20, 0, -10);

		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1;
		size_t barrelCount = 1;

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);

		EXPECT_TRUE(!SM.GetLeadPoint3D().has_value());

	}

	void testStartCalculationsMultipleBarrels3D_5()
	{
		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		///////////Исходные данные////////////

		weaponSystem.transform.position = glm::dvec3(217.0, 20.0, -65.0);
		//Поворот локальной системы на 20 градусов по часовой стрелке
		weaponSystem.transform.RotationToQuat(20, weaponSystem.transform.localAxisY);
		weaponSystem.externalBallisticsData = externalBallisticsData;
		weaponSystem.smallArms.SetRateOfFire(1000);

		uav.transform.position = glm::dvec3(30, 150, 90);
		uav.transform.linearVelocity = glm::dvec3(16, 16, -16);

		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);


		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(200);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(18.2);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(9.4666);

		weaponSystem.ammo.InsertMeasuresOfDispersion(0, 0.0001*100, 0.0001*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.1224*100, 0.1224*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.2448*100, 0.2448*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(300, 0.3672*100, 0.3672*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(400, 0.4896*100, 0.4896*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(500, 0.612*100, 0.612*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(600, 0.7344*100, 0.7344*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(700, 0.8874*100, 0.8568*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(800, 1.0404*100, 0.9792*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(900, 1.1934*100, 1.1016*100, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(1000, 1.377*100, 1.2546*100, 0, 0);

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1;
		size_t barrelCount = 1;

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);

		EXPECT_TRUE(SM.GetLeadPoint3D().has_value());


		/*struct InterpolatedTrajectoryParameters;

		std::string path = "InterpolatedTrajectory.txt";

		std::ofstream file;

		file.open(path, std::ofstream::app);

		for (size_t index = 0; index != ballisticsOfScatteredShots.begin()->second.size(); ++index)

		{
			file << ballisticsOfScatteredShots.begin()->second[index].x << " " << ballisticsOfScatteredShots.begin()->second[index].y << " " << ballisticsOfScatteredShots.begin()->second[index].z << std::endl;
		}

		file.close();*/

	}

	void testStartCalculationsMultipleBarrels3D_6()
	{
		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		uav.SetFileName("MAVIC.gltf");


		uav.SetGeometryProperties(UAV::FileType::GLTF);

		uav.UpdateGeometry();

		///////////Исходные данные////////////

		weaponSystem.transform.position = glm::dvec3(300.0, 40.0, 50.0);
		weaponSystem.transform.RotationToQuat(120, weaponSystem.transform.localAxisY);
		weaponSystem.externalBallisticsData = externalBallisticsData;
		weaponSystem.smallArms.SetRateOfFire(1000);

		uav.transform.position = glm::dvec3(-100, 200, 10);
		uav.transform.linearVelocity = glm::dvec3(19.006, -7.6025, 1.9006);

		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);


		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(200);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(18.2);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(9.4666);

		weaponSystem.ammo.InsertMeasuresOfDispersion(0, 0.0001, 0.0001, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.1224, 0.1224, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.2448, 0.2448, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(300, 0.3672, 0.3672, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(400, 0.4896, 0.4896, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(500, 0.612, 0.612, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(600, 0.7344, 0.7344, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(700, 0.8874, 0.8568, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(800, 1.0404, 0.9792, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(900, 1.1934, 1.1016, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(1000, 1.377, 1.2546 , 0, 0);

		//struct interpolatedtrajectoryparameters;

		//size_t shot_number = 1;

		//for (auto& trajectoryParameters : weaponSystem.externalBallisticsData.interpolatedBallisticsOfScatteredShots)
		//{
		//	std::string path = "interpolatedtrajectory " + std::to_string(shot_number) + " shot_number" + ".txt";

		//	std::ofstream file;
		//	file.open(path, std::ofstream::app);

		//	for (size_t index = 0; index < trajectoryParameters.second.size(); ++index)
		//	{
		//		file << trajectoryParameters.second[index].x << " " << trajectoryParameters.second[index].y << " " << trajectoryParameters.second[index].z << std::endl;
		//	}

		//	++shot_number;
		//	file.close();
		//}

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1;
		size_t barrelCount = 1;

		//weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::withoutTracking;
		weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::tracking;

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);
	}

	void testStartCalculationsMultipleBarrels3D_7()
	{
		ParseTXTBallistics ballistics;
		
		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		///////////Исходные данные////////////

		/*auto start = std::chrono::high_resolution_clock::now();*/

		weaponSystem.externalBallisticsData = ballistics.GetBallisticsData();

		/*auto stop = std::chrono::high_resolution_clock::now();
		auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
		std::cout << "GetData = " << duration << '\n';*/
		
		weaponSystem.transform.position = glm::dvec3(-100.0, -30.0, -350.0);
		weaponSystem.transform.RotationToQuat(210, weaponSystem.transform.localAxisY);
		weaponSystem.smallArms.SetRateOfFire(800);

		uav.transform.position = glm::dvec3(-200, 300, -100);
		uav.transform.linearVelocity = glm::dvec3(30, -20, -20);
		
		uav.SetFileName("MAVIC.gltf");
		
		uav.SetGeometryProperties(UAV::FileType::GLTF);
		
		uav.UpdateGeometry();

		/*auto start2 = std::chrono::high_resolution_clock::now();*/

		// Построили дерево
		externalBallistics.Build2DTree(weaponSystem.externalBallisticsData.quadranglesCenterCloud, 128, 2);

		/*auto stop2 = std::chrono::high_resolution_clock::now();
		auto duration2 = duration_cast<std::chrono::milliseconds>(stop2 - start2);
		std::cout << "Build2DTree = " << duration2 << '\n';*/

		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(50);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(20);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(100);

		weaponSystem.ammo.InsertMeasuresOfDispersion(0, 0.0001, 0.0001, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.1224, 0.1224, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.2448, 0.2448, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(300, 0.3672, 0.3672, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(400, 0.4896, 0.4896, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(500, 0.612, 0.612, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(600, 0.7344, 0.7344, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(700, 0.8874, 0.8568, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(800, 1.0404, 0.9792, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(900, 1.1934, 1.1016, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(1000, 1.377, 1.2546, 0, 0);

		/*struct interpolatedtrajectoryparameters;

		size_t shot_number = 1;


		std::string path = "interpolatedtrajectory " + std::to_string(shot_number) + " shot_number" + ".txt";

		std::ofstream file;
		file.open(path, std::ofstream::app);

		for (auto& trajectoryParameters : ballisticsOfScatteredShot.begin()->second)
		{
			file << trajectoryParameters.x << " " << trajectoryParameters.y << " " << trajectoryParameters.z << std::endl;
		}

		++shot_number;
		file.close();*/

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1000;
		size_t barrelCount = 1;

		//weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::withoutTracking;
		weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::tracking;
		
		/*auto start3 = std::chrono::high_resolution_clock::now();*/

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);

		/*auto stop3 = std::chrono::high_resolution_clock::now();
		auto duration3 = duration_cast<std::chrono::milliseconds>(stop3 - start3);
		std::cout << "StartCalculations = " << duration3 << '\n';*/
	}

	void testStartCalculationsMultipleBarrels3D_8()
	{
		ParseTXTBallistics ballistics;

		ShootingModel SM;
		ADSPWeaponSystem weaponSystem;
		UAV uav;

		///////////Исходные данные////////////

		/*auto start = std::chrono::high_resolution_clock::now();*/

		weaponSystem.externalBallisticsData = ballistics.GetBallisticsData();

		/*auto stop = std::chrono::high_resolution_clock::now();
		auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
		std::cout << "GetData = " << duration << '\n';*/

		weaponSystem.transform.position = glm::dvec3(50.0, 10.0, -20.0);
		weaponSystem.transform.RotationToQuat(0, weaponSystem.transform.localAxisY);
		weaponSystem.smallArms.SetRateOfFire(600);

		uav.transform.position = glm::dvec3(-40, 100, 10);
		uav.transform.linearVelocity = glm::dvec3(0, -12, -12);

		uav.SetFileName("MAVIC.gltf");

		uav.SetGeometryProperties(UAV::FileType::GLTF);

		uav.UpdateGeometry();

		/*auto start2 = std::chrono::high_resolution_clock::now();*/

		// Построили дерево
		externalBallistics.Build2DTree(weaponSystem.externalBallisticsData.quadranglesCenterCloud, 128, 2);

		/*auto stop2 = std::chrono::high_resolution_clock::now();
		auto duration2 = duration_cast<std::chrono::milliseconds>(stop2 - start2);
		std::cout << "Build2DTree = " << duration2 << '\n';*/

		weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(100);
		weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(50);
		weaponSystem.rws.WithServo;

		weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-90);
		weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
		weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
		weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);

		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(0);
		weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(0);

		weaponSystem.ammo.InsertMeasuresOfDispersion(0, 0.0001, 0.0001, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.1224, 0.1224, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.2448, 0.2448, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(300, 0.3672, 0.3672, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(400, 0.4896, 0.4896, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(500, 0.612, 0.612, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(600, 0.7344, 0.7344, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(700, 0.8874, 0.8568, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(800, 1.0404, 0.9792, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(900, 1.1934, 1.1016, 0, 0);
		weaponSystem.ammo.InsertMeasuresOfDispersion(1000, 1.377, 1.2546, 0, 0);

		/*struct interpolatedtrajectoryparameters;

		size_t shot_number = 1;


		std::string path = "interpolatedtrajectory " + std::to_string(shot_number) + " shot_number" + ".txt";

		std::ofstream file;
		file.open(path, std::ofstream::app);

		for (auto& trajectoryParameters : ballisticsOfScatteredShot.begin()->second)
		{
			file << trajectoryParameters.x << " " << trajectoryParameters.y << " " << trajectoryParameters.z << std::endl;
		}

		++shot_number;
		file.close();*/

		size_t burstLength = 25;
		int aimingPoint = 12;
		size_t simulationCount = 1000;
		size_t barrelCount = 1;

		//weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::withoutTracking;
		weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::tracking;

		/*auto start3 = std::chrono::high_resolution_clock::now();*/

		SM.StartCalculationsMultipleBarrels3D(weaponSystem, externalBallistics, uav, burstLength, aimingPoint, simulationCount, barrelCount);

		/*auto stop3 = std::chrono::high_resolution_clock::now();
		auto duration3 = duration_cast<std::chrono::milliseconds>(stop3 - start3);
		std::cout << "StartCalculations = " << duration3 << '\n';*/
	}

private:

	std::vector<ExternalBallisticsParameters> externalBallisticsVector;
	QuadranglesCenterCloud quadranglesCenterCloud;
	std::map<double, std::vector<ExternalBallisticsParameters>> externalBallisticsMap;
	ExternalBallisticsData externalBallisticsData;
};


// double FindDistanceOfTargetProjectionXZ //

//TEST(ShootingModelDebug, ShootingModelWithMultipleBarrel)
//{
//	ADSPWeaponSystem weaponSystem;
//
//	weaponSystem.fireControl.SetTypeOfLead(FireControlSystem::TypeOfLead::tracking);
//
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(0, 0.0001);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(100, 0.11);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(200, 0.23);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(300, 0.37);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(400, 0.53);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(500, 0.72);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(600, 0.93);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(700, 1.18);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(800, 1.48);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(900, 1.80);
//	weaponSystem.ammo.InsertEstimatedTimeToArrival(1000, 2.15);
//
//	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(20);
//	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(320);
//
//	weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-10);
//	weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
//	weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
//	weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);
//	weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(30);
//	weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(60);
//
//	weaponSystem.transform.position = glm::dvec3(0.0, 0.0, 0.0);
//
//	UAV uav;
//	uav.transform.position = glm::dvec3(0, 50.0, 100);
//	uav.transform.linearVelocity = glm::dvec3(0.0, 0.0, -16.0);
//
//	int aimingPoint = 1;
//
//	double distanceToTarget = glm::distance(weaponSystem.transform.position, uav.transform.position);
//
//	ShootingModel sm;
//
//	sm.StartCalculationsMultipleBarrels(weaponSystem, uav, 10, 1, 1000, 1);
//
//
//
//
//	EXPECT_TRUE(true);
//}
TEST(IsLineIntersectAABB, intersectionTrue) {
	ShootingModel sm;
	glm::dvec3 lineStart = glm::dvec3(0.0, 0.0, 0.0);
	glm::dvec3 lineEnd = glm::dvec3(1.0, 0.0, 0.0);
	AABB aabb;
	aabb.vertexMin = glm::dvec3(0.5, -1.0, -1.0);
	aabb.vertexMax = glm::dvec3(2, 1.0, 1.0);
	EXPECT_TRUE(sm.IsSegmentInAABBOrIntersect(lineStart, lineEnd, aabb));
}

TEST(IsLineIntersectAABB, lineInsideAABB) {
	ShootingModel sm;
	glm::dvec3 lineStart = glm::dvec3(0.6, 0.0, 0.0);
	glm::dvec3 lineEnd = glm::dvec3(1.0, 0.0, 0.0);
	AABB aabb;
	aabb.vertexMin = glm::dvec3(0.5, -1.0, -1.0);
	aabb.vertexMax = glm::dvec3(2, 1.0, 1.0);
	EXPECT_TRUE(sm.IsSegmentInAABBOrIntersect(lineStart, lineEnd, aabb));
}

TEST(IsLineIntersectAABB, rayDirectionButNotIntersect) {
	ShootingModel sm;
	glm::dvec3 lineStart = glm::dvec3(-10.0, 0.0, 0.0);
	glm::dvec3 lineEnd = glm::dvec3(-9.0, 0.0, 0.0);
	AABB aabb;
	aabb.vertexMin = glm::dvec3(0.5, -1.0, -1.0);
	aabb.vertexMax = glm::dvec3(2, 1.0, 1.0);
	EXPECT_FALSE(sm.IsSegmentInAABBOrIntersect(lineStart, lineEnd, aabb));
}

TEST(IsLineIntersectAABB, OnEdge) {
	ShootingModel sm;
	glm::dvec3 lineStart = glm::dvec3(0.0, 0.0, 0.0);
	glm::dvec3 lineEnd = glm::dvec3(1.0, 0.0, 0.0);
	AABB aabb;
	aabb.vertexMin = glm::dvec3(1, -1.0, -1.0);
	aabb.vertexMax = glm::dvec3(2, 1.0, 1.0);
	EXPECT_TRUE(sm.IsSegmentInAABBOrIntersect(lineStart, lineEnd, aabb));
}

TEST(HitReg3D, IntersectInside)
{
	ShootingModel sm;
	glm::dvec3 fVec = glm::dvec3(0, 0, 0);
	glm::dvec3 sVec = glm::dvec3(0, 10, 0);
	ObjectGeometry::Triangle triangle;
	triangle.vertex1 = glm::dvec3(10, 5, 0);
	triangle.vertex2 = glm::dvec3(-10, 5, 10);
	triangle.vertex3 = glm::dvec3(-10, 5, -10);
	bool isHit = sm.LineSegmentTriangleIntersection3D(fVec, sVec, triangle);
	EXPECT_TRUE(isHit);
}

TEST(HitReg3D, IntersectOutside)
{
	ShootingModel sm;
	glm::dvec3 fVec = glm::dvec3(11, 0, 0);
	glm::dvec3 sVec = glm::dvec3(11, 10, 0);
	ObjectGeometry::Triangle triangle;
	triangle.vertex1 = glm::dvec3(10, 5, 0);
	triangle.vertex2 = glm::dvec3(-10, 5, 10);
	triangle.vertex3 = glm::dvec3(-10, 5, -10);
	bool isHit = sm.LineSegmentTriangleIntersection3D(fVec, sVec, triangle);
	EXPECT_FALSE(isHit);
}

TEST(HitReg3D, IntersectOnVertex)
{
	ShootingModel sm;
	glm::dvec3 fVec = glm::dvec3(10, 0, 0);
	glm::dvec3 sVec = glm::dvec3(10, 5, 0);
	ObjectGeometry::Triangle triangle;
	triangle.vertex1 = glm::dvec3(10, 5, 0);
	triangle.vertex2 = glm::dvec3(-10, 5, 10);
	triangle.vertex3 = glm::dvec3(-10, 5, -10);
	bool isHit = sm.LineSegmentTriangleIntersection3D(fVec, sVec, triangle);
	EXPECT_TRUE(isHit);
}

TEST(HitReg3D, IntersectOnEdge)
{
	ShootingModel sm;
	glm::dvec3 fVec = glm::dvec3(-10, 0, 0);
	glm::dvec3 sVec = glm::dvec3(-10, 5, 0);
	ObjectGeometry::Triangle triangle;
	triangle.vertex1 = glm::dvec3(10, 5, 0);
	triangle.vertex2 = glm::dvec3(-10, 5, 10);
	triangle.vertex3 = glm::dvec3(-10, 5, -10);
	bool isHit = sm.LineSegmentTriangleIntersection3D(fVec, sVec, triangle);
	EXPECT_TRUE(isHit);
}

TEST(DistanceOfTargetProjectionXZ, PositiveInput)
{
	TestDistanceOfTargetProjectionXZ distance;
	EXPECT_NEAR(distance.CallFindDistanceOfTargetProjectionXZ(glm::dvec3(60, 100, 40), glm::dvec3(10, 60, 20)), 53.85, 0.1);
}

TEST(DistanceOfTargetProjectionXZ, NegativeInput)
{
	TestDistanceOfTargetProjectionXZ distance;
	EXPECT_NEAR(distance.CallFindDistanceOfTargetProjectionXZ(glm::dvec3(-60, -100, -100), glm::dvec3(-40, -60, -20)), 82.46, 0.1);
}

TEST(DistanceOfTargetProjectionXZ, MixedInput)
{
	TestDistanceOfTargetProjectionXZ distance;
	EXPECT_NEAR(distance.CallFindDistanceOfTargetProjectionXZ(glm::dvec3(25, 100, 33), glm::dvec3(-34, 200, -14)), 75.43, 0.1);
}

TEST(DistanceOfTargetProjectionXZ, ZeroValue)
{
	TestDistanceOfTargetProjectionXZ distance;
	EXPECT_EQ(distance.CallFindDistanceOfTargetProjectionXZ(glm::dvec3(0, 0, 0), glm::dvec3(0, 200, 0)), 0);
}




// double PointInTriangle //

TEST(PointInTriangle, PointIn)
{
	TestPointInTriangle pointInTriangle;
	EXPECT_EQ(pointInTriangle.CallPointInTriangle(glm::dvec3 (3.94, 10.64, 0), glm::dvec3(-9.26, 7, 0), glm::dvec3(14.7, 7, 0), glm::dvec3(-9.2, 23, 0)), true);
}

TEST(PointInTriangle, PointOut)
{
	TestPointInTriangle pointInTriangle;
	EXPECT_EQ(pointInTriangle.CallPointInTriangle(glm::dvec3(24.71, 10.64, 0), glm::dvec3(12.45, -5.98, 0), glm::dvec3(-9.32, -2.63, 0), glm::dvec3(-5.29, 14.45, 0)), false);
}

TEST(PointInTriangle, PointOnEdge)
{
	TestPointInTriangle pointInTriangle;
	EXPECT_EQ(pointInTriangle.CallPointInTriangle(glm::dvec3(9.61, 7.69, 0), glm::dvec3(0, 0, 0), glm::dvec3(-7.76, -15, 0), glm::dvec3(13.39, -11.11, 0)), false);
}

TEST(PointInTriangle, PointOnTop)
{
	TestPointInTriangle pointInTriangle;
	EXPECT_EQ(pointInTriangle.CallPointInTriangle(glm::dvec3(-8.79, -6, 0), glm::dvec3(-8.79, -6, 0), glm::dvec3(-3.04, -24.11, 0), glm::dvec3(16.89, -17.48, 0)), true);
}




// FindHitPoint // 
TEST(HitPoint, NormalDistribution)
{
	Ammo measureOfDispersion;
	
	measureOfDispersion.InsertMeasuresOfDispersion(100, 0.2, 0.27, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(200, 0.38, 0.51, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(300, 0.58, 0.77, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(400, 0.76, 0.98, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(500, 0.98, 1.31, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(600, 1.16, 1.55, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(700, 1.34, 1.77, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(800, 1.52, 2.03, 0, 0);

	TestFindHitPoint normalDistribution;

	EXPECT_EQ(normalDistribution.IsDistributionNormal(glm::dvec2(0.0, 0.0),  glm::dvec2(0.0, 0.0),   100,  measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::X), true);
	EXPECT_EQ(normalDistribution.IsDistributionNormal(glm::dvec2(2.0, 3.0),  glm::dvec2(0.0, 2.0),   800,  measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::Y), true);
	EXPECT_EQ(normalDistribution.IsDistributionNormal(glm::dvec2(-4, -10.0), glm::dvec2(0.0, -22.0), 15,   measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::Y), true);
	EXPECT_EQ(normalDistribution.IsDistributionNormal(glm::dvec2(-4, 20.0),  glm::dvec2(0, -10.0),   1,    measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::X), true);
}

TEST(HitPoint, IsHitPointRangesCorrect)
{
	Ammo measureOfDispersion;

	measureOfDispersion.InsertMeasuresOfDispersion(100,  0.459,   0.4896, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(200,  0.918,   0.9792, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(300,  1.377,   1.4688, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(400,  1.836,   1.9584, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(500,  2.295,   2.448,  0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(600,  2.754,   2.9376, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(700,  3.213,   3.4272, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(800,  3.672,   3.9168, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(900,  4.131,   4.437,  0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(1000,  4.59,   4.9572, 0, 0);

	TestFindHitPoint hitPointRanges;

	EXPECT_EQ(hitPointRanges.IsHitPointRangesCorrect(glm::dvec2(0.0, 0.0),  glm::dvec2(0.0, 0.0), 100,  measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::X), true);
	EXPECT_EQ(hitPointRanges.IsHitPointRangesCorrect(glm::dvec2(2.0, 3.0),  glm::dvec2(0.0, 2.0), 900,  measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::Y), true);
	EXPECT_EQ(hitPointRanges.IsHitPointRangesCorrect(glm::dvec2(-4, -10.0), glm::dvec2(0.0, -22.0), 15, measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::Y), true);
	EXPECT_EQ(hitPointRanges.IsHitPointRangesCorrect(glm::dvec2(-4, 20.0),  glm::dvec2(0, -10.0), 0,    measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::X), true);
}


TEST(HitPoint100M, NormalDistribution)
{
	Ammo measureOfDispersion;

	measureOfDispersion.InsertMeasuresOfDispersion(100, 0.2, 0.27, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(200, 0.38, 0.51, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(300, 0.58, 0.77, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(400, 0.76, 0.98, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(500, 0.98, 1.31, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(600, 1.16, 1.55, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(700, 1.34, 1.77, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(800, 1.52, 2.03, 0, 0);

	TestFindHitPoint100M normalDistribution;

	EXPECT_EQ(normalDistribution.IsDistributionNormal(glm::dvec2(0.0, 0.0),  measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::X), true);
	EXPECT_EQ(normalDistribution.IsDistributionNormal(glm::dvec2(0, 0),      measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::Y), true);
}

TEST(HitPoint100M, IsHitPointRangesCorrect)
{
	Ammo measureOfDispersion;

	measureOfDispersion.InsertMeasuresOfDispersion(100, 0.459, 0.4896, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(200, 0.918, 0.9792, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(300, 1.377, 1.4688, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(400, 1.836, 1.9584, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(500, 2.295, 2.448,  0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(600, 2.754, 2.9376, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(700, 3.213, 3.4272, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(800, 3.672, 3.9168, 0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(900, 4.131, 4.437,  0, 0);
	measureOfDispersion.InsertMeasuresOfDispersion(1000, 4.59, 4.9572, 0, 0);

	TestFindHitPoint100M hitPointRanges;

	EXPECT_EQ(hitPointRanges.IsHitPointRangesCorrect(glm::dvec2(0.0, 0.0),   measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::X), true);
	EXPECT_EQ(hitPointRanges.IsHitPointRangesCorrect(glm::dvec2(0.0, 0.0), measureOfDispersion.GetMeasuresOfDispersionMap(), Coordinate::Y), true);
	
}

TEST_F(TestShootingModel, testStartCalculationsMultipleBarrels3D)
{
	GetData();
	//testStartCalculationsMultipleBarrels3D_1();
	/*testStartCalculationsMultipleBarrels3D_2();
	testStartCalculationsMultipleBarrels3D_3();
	testStartCalculationsMultipleBarrels3D_4();*/
	//testStartCalculationsMultipleBarrels3D_5();
	//testStartCalculationsMultipleBarrels3D_6();
	//testStartCalculationsMultipleBarrels3D_7();
	testStartCalculationsMultipleBarrels3D_8();
}