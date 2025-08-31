#include <gtest/gtest.h>

#include <filesystem>
#include <random>
#include <fstream>

#include "FCS.h"
#include "ExternalBallistics.h"
#include "ADSystem.h"

TEST(FCS, CalculateEtaWithRotationTime)
{
	ADSPWeaponSystem weaponSystem;

	weaponSystem.ammo.InsertEstimatedTimeToArrival(0, 0.0001);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(100, 0.11);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(200, 0.23);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(300, 0.37);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(400, 0.53);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(500, 0.72);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(600, 0.93);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(700, 1.18);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(800, 1.48);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(900, 1.80);
	weaponSystem.ammo.InsertEstimatedTimeToArrival(1000, 2.15);

	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(20);
	weaponSystem.rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(320);

	weaponSystem.rws.rotationParams.SetTurretMinElevationAngle(-10);
	weaponSystem.rws.rotationParams.SetTurretMinHorizontalAngle(0);
	weaponSystem.rws.rotationParams.SetTurretMaxElevationAngle(90);
	weaponSystem.rws.rotationParams.SetTurretMaxHorizontalAngle(360);
	weaponSystem.rws.rotationParams.SetTurretElevationRotationSpeed(30);
	weaponSystem.rws.rotationParams.SetTurretHorizontalRotationSpeed(60);

	weaponSystem.transform.position = glm::dvec3(0.0, 0.0, 0.0);

	UAV uav;
	uav.transform.position = glm::dvec3(0, 50.0, 100);
	uav.transform.linearVelocity = glm::dvec3(0.0, 0.0, -16.0);

	int aimingPoint = 1;

	double distanceToTarget = glm::distance(weaponSystem.transform.position, uav.transform.position);

	weaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(weaponSystem.transform.position, uav.transform.position, uav.transform.linearVelocity, aimingPoint,
		weaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, weaponSystem.ammo.GetEstimatedTimeToArrivalMap());

	double eta = weaponSystem.fireControl.GetETA();
	glm::dvec3 lp = weaponSystem.fireControl.GetLeadPoint();

	weaponSystem.fireControl.CalculateLeadPointViaSpeedAndAimPoint(weaponSystem.rws, weaponSystem.transform.position, uav.transform.position, uav.transform.linearVelocity, aimingPoint,
		weaponSystem.smallArms.GetTimeBetweenShots(), distanceToTarget, weaponSystem.ammo.GetEstimatedTimeToArrivalMap());

	eta = weaponSystem.fireControl.GetETA();
	lp = weaponSystem.fireControl.GetLeadPoint();




	EXPECT_TRUE(true);
}

class TestFCS : public ::testing::Test {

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

	void testFindETA3D_1()
	{
		FireControlSystem FCS;
		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);
		
		std::optional<double> eta = FCS.FindETA3D({ 0, 0, 0 }, { 400, 150, 50 }, { -10, 0, 0 }, externalBallisticsData, externalBallistics);
		EXPECT_NEAR(*eta, 3.95, 0.1);
	}

	void testFindETA3D_2()
	{
		FireControlSystem FCS;
		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);
		std::optional<double> eta = FCS.FindETA3D({ 0, 0, 0 }, { 300, 324, -100 }, { 0, 0, -5 }, externalBallisticsData, externalBallistics);
		EXPECT_NEAR(*eta, 6.18, 0.1);
	}

	void testFindETA3D_3()
	{
		FireControlSystem FCS;
		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);
		std::optional<double> eta = FCS.FindETA3D({ 0, 0, 0 }, { -400, 30, 0 }, { 0, 0, -300 }, externalBallisticsData, externalBallistics);
		EXPECT_TRUE(!eta.has_value());
	}

	void testFindETA3D_4()
	{
		FireControlSystem FCS;
		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);
		std::optional<double> eta = FCS.FindETA3D({ 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, externalBallisticsData, externalBallistics);
		EXPECT_NEAR(*eta, 0, 0.0001);
	}

	void testLeadPoint_1()
	{
		FireControlSystem FCS;
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);

		ADSPWeaponSystem weaponSystem;

		//Позиция в глобальной системе координат
		weaponSystem.transform.position = glm::dvec3(0, 0, 0);

		RWS rws;
		rws.rotationParams.SetTurretElevationRotationSpeed(30);
		rws.rotationParams.SetTurretHorizontalRotationSpeed(60);
		rws.WithServo;

		rws.rotationParams.SetTurretMinElevationAngle(-90);
		rws.rotationParams.SetTurretMaxElevationAngle(90);
		rws.rotationParams.SetTurretMinHorizontalAngle(0);
		rws.rotationParams.SetTurretMaxHorizontalAngle(360);

		rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(0);
		rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(0);

		weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::withoutTracking;

		FCS.CalculateLeadPointViaSpeedAndAimPoint3D(rws, weaponSystem.transform, { 952, 316, 50 }, { 2, 0, 0 }, 12, 0.02, externalBallisticsData, externalBallistics, weaponSystem.fireControl.typeOfLead, std::nullopt);
		std::optional<glm::dvec3> leadPoint = FCS.GetLeadPoint3D();
		EXPECT_TRUE(!leadPoint.has_value());
	}

	void testFindCircleCurveIntersection_1()
	{
		std::map<double, std::vector<InterpolatedTrajectoryParameters>> interpolatedBallistics;
		
		InterpolatedTrajectoryParameters interpolatedTrajectoryParameters;
		std::vector<InterpolatedTrajectoryParameters> Vec;

		interpolatedTrajectoryParameters.x = 0;
		interpolatedTrajectoryParameters.z = 0;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 28.96;
		interpolatedTrajectoryParameters.z = 7.44;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 67.01;
		interpolatedTrajectoryParameters.z = 18.48;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 95.19;
		interpolatedTrajectoryParameters.z = 28.93;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 130.05;
		interpolatedTrajectoryParameters.z = 45.2;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 165.55;
		interpolatedTrajectoryParameters.z = 72.19;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 187.9;
		interpolatedTrajectoryParameters.z = 108.51;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedBallistics.insert(std::make_pair(0, Vec));

		FireControlSystem FCS;
		glm::dvec3 leadPoint3D = glm::dvec3 (-283.15, 100, 90.24);
		auto coordinateXZ = FCS.FindCircleCurveIntersection(glm::dvec3(-119.97, 30, 167.64), interpolatedBallistics, leadPoint3D);
		EXPECT_NEAR(coordinateXZ.x, 165.55, 0.1);
		EXPECT_NEAR(coordinateXZ.y, 72.19, 0.1);
	}
	
	void testFindCircleCurveIntersection_2()
	{
		std::map<double, std::vector<InterpolatedTrajectoryParameters>> interpolatedBallistics;

		InterpolatedTrajectoryParameters interpolatedTrajectoryParameters;
		std::vector<InterpolatedTrajectoryParameters> Vec;

		interpolatedTrajectoryParameters.x = 0;
		interpolatedTrajectoryParameters.z = 0;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 49.49;
		interpolatedTrajectoryParameters.z = -20.96;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 96.35;
		interpolatedTrajectoryParameters.z = -30.16;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 130.23;
		interpolatedTrajectoryParameters.z = -42.29;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedTrajectoryParameters.x = 172.9;
		interpolatedTrajectoryParameters.z = -63.63;
		Vec.push_back(interpolatedTrajectoryParameters);

		interpolatedBallistics.insert(std::make_pair(0, Vec));

		FireControlSystem FCS;
		glm::dvec3 leadPoint3D = glm::dvec3(99.77, -10, -151.41);
		auto coordinateXZ = FCS.FindCircleCurveIntersection(glm::dvec3(235.38, 0.0, -244.25), interpolatedBallistics, leadPoint3D);
		EXPECT_NEAR(coordinateXZ.x, 154.96, 0.1);
		EXPECT_NEAR(coordinateXZ.y, -54.66, 0.1);
	}

	void testCalculateRotationAngleXZ_1()
	{
		//FireControlSystem FCS;

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-205.36, -1, -394.45);

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-320.5, -1, -396.06);

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-449.7, -1, -136.84);

		ADSPWeaponSystem weaponSystem;
		weaponSystem.transform.position = glm::dvec3(190.31, -1, 224.1);
		//Поворот локальной системы на 30 градусов против часовой стрелки
		weaponSystem.transform.RotationToQuat(45.2, weaponSystem.transform.localAxisY);

		std::optional<glm::dvec3> leadPoint = glm::dvec3(347.86, 3, 164.77);

		glm::dvec3 pointCoordinate3D = glm::dvec3(162.19, 0, -45.08);

		double angleXZ = weaponSystem.fireControl.CalculateRotationAngleXZ(weaponSystem.transform, pointCoordinate3D, *leadPoint);

		EXPECT_NEAR(angleXZ, 309, 1);

	}

	void testCalculateRotationAngleXZ_2()
	{
		//FireControlSystem FCS;

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-205.36, -1, -394.45);

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-320.5, -1, -396.06);

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-449.7, -1, -136.84);

		ADSPWeaponSystem weaponSystem;
		weaponSystem.transform.position = glm::dvec3(-258.13, 0, -227.92);
		//Поворот локальной системы на 30 градусов против часовой стрелки
		weaponSystem.transform.RotationToQuat(-30, weaponSystem.transform.localAxisY);

		std::optional<glm::dvec3> leadPoint = glm::dvec3(-97.09, -1, -178.87);
		
		glm::dvec3 pointCoordinate3D = glm::dvec3(165.39, 3, 31.4);

		double angleXZ = weaponSystem.fireControl.CalculateRotationAngleXZ(weaponSystem.transform, pointCoordinate3D, *leadPoint);

		EXPECT_NEAR(angleXZ, 36.2, 0.2);

	}

	void testCalculateRotationAngleXZ_3()
	{
		//FireControlSystem FCS;

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-205.36, -1, -394.45);

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-320.5, -1, -396.06);

		//std::optional<glm::dvec3> leadPoint = glm::dvec3(-449.7, -1, -136.84);

		ADSPWeaponSystem weaponSystem;
		weaponSystem.transform.position = glm::dvec3(0.0, 0.0, 0.0);
		//Поворот локальной системы на 30 градусов против часовой стрелки
		weaponSystem.transform.RotationToQuat(0, weaponSystem.transform.localAxisY);

		std::optional<glm::dvec3> leadPoint = glm::dvec3(50, 0, 0);

		glm::dvec3 pointCoordinate3D = glm::dvec3(47.68, 0, 15.05);

		double angleXZ = weaponSystem.fireControl.CalculateRotationAngleXZ(weaponSystem.transform, pointCoordinate3D, *leadPoint);

		EXPECT_NEAR(angleXZ, 342, 1);

	}

	void testCalculateLeadPointViaSpeedAndAimPoint3D_1()
	{

		FireControlSystem FCS;
		ADSPWeaponSystem weaponSystem;

		weaponSystem.transform.position = glm::dvec3(50.0, 0.0, 100.0);
		//Поворот локальной системы на 60 градусов по часовой стрелке
		weaponSystem.transform.RotationToQuat(60, weaponSystem.transform.localAxisY);

		glm::dvec3 targetPosition = glm::dvec3(430, 243, -100);
	
		// Построили дерево
		externalBallistics.Build2DTree(quadranglesCenterCloud, 4, 2);

		RWS rws;
		rws.rotationParams.SetTurretElevationRotationSpeed(30);
		rws.rotationParams.SetTurretHorizontalRotationSpeed(60);
		rws.WithServo;

		rws.rotationParams.SetTurretMinElevationAngle(-90);
		rws.rotationParams.SetTurretMaxElevationAngle(90);
		rws.rotationParams.SetTurretMinHorizontalAngle(0);
		rws.rotationParams.SetTurretMaxHorizontalAngle(360);

		rws.rwsCurrentPosition.SetTurretCurrentElevationAngle(0);
		rws.rwsCurrentPosition.SetTurretCurrentHorizontalAngle(0);

		weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::withoutTracking;

		FCS.CalculateLeadPointViaSpeedAndAimPoint3D(rws, weaponSystem.transform, targetPosition, glm::dvec3(-10, 0, -10), 12, 0.2, externalBallisticsData, externalBallistics, weaponSystem.fireControl.typeOfLead, std::nullopt);
		
		EXPECT_NEAR(FCS.leadPoint3D.value().x, 335.9, 0.1);
		EXPECT_NEAR(FCS.leadPoint3D.value().y, 243, 0.001);
		EXPECT_NEAR(FCS.leadPoint3D.value().z, -194, 0.1);
	}

	void testRotateCoordinatesInCoordinateSystem_1()
	{
		FireControlSystem FCS;
		
		glm::dvec3 rotationAxis(0, 1, 0);
		double rotationAngle = 156.6;
		glm::dvec3 coordinates(10, -2, 17);

		FCS.RotateCoordinatesInCoordinateSystem(rotationAxis, rotationAngle, coordinates.x, coordinates.y, coordinates.z);
		
		EXPECT_NEAR(coordinates.x, - 15.8, 0.2);
		EXPECT_NEAR(coordinates.y, -2, 0.001);
		EXPECT_NEAR(coordinates.z, -11.7, 0.2);
	}

	void testRotateCoordinatesInCoordinateSystem_2()
	{
		FireControlSystem FCS;

		glm::dvec3 rotationAxis(0, 1, 0);
		double rotationAngle = 345.5;
		glm::dvec3 coordinates(19.72, 0, 0);

		FCS.RotateCoordinatesInCoordinateSystem(rotationAxis, rotationAngle, coordinates.x, coordinates.y, coordinates.z);

		EXPECT_NEAR(coordinates.x, 19.1, 0.2);
		EXPECT_NEAR(coordinates.y, 0, 0.001);
		EXPECT_NEAR(coordinates.z, -4.8, 0.2);
	}

	void testRotateCoordinatesInCoordinateSystem_3()
	{
		FireControlSystem FCS;

		glm::dvec3 rotationAxis(0, 1, 0);
		double rotationAngle = 345.5;
		glm::dvec3 coordinates(19.72, 0, 0);

		FCS.RotateCoordinatesInCoordinateSystem(rotationAxis, rotationAngle, coordinates.x, coordinates.y, coordinates.z);

		EXPECT_NEAR(coordinates.x, 19.1, 0.2);
		EXPECT_NEAR(coordinates.y, 0, 0.001);
		EXPECT_NEAR(coordinates.z, -4.8, 0.2);
	}


private:

	std::vector<ExternalBallisticsParameters> externalBallisticsVector;
	QuadranglesCenterCloud quadranglesCenterCloud;
	std::map<double, std::vector<ExternalBallisticsParameters>> externalBallisticsMap;
	ExternalBallisticsData externalBallisticsData;
};

TEST_F(TestFCS, testFindETA3D)
{
	GetData();
	testFindETA3D_1();
	testFindETA3D_2();
	testFindETA3D_3();
	testFindETA3D_4();
}


TEST_F(TestFCS, testFindCircleCurveIntersection)
{
	testFindCircleCurveIntersection_1();
	testFindCircleCurveIntersection_2();
}

TEST_F(TestFCS, testCalculateRotationAngleXZ)
{
	testCalculateRotationAngleXZ_1();
	testCalculateRotationAngleXZ_2();
	testCalculateRotationAngleXZ_3();
}

TEST_F(TestFCS, testCalculateLeadPointViaSpeedAndAimPoint3D)
{
	GetData();
	testLeadPoint_1();
	testCalculateLeadPointViaSpeedAndAimPoint3D_1();
}

TEST_F(TestFCS, testRotateCoordinatesInCoordinateSystem)
{
	testRotateCoordinatesInCoordinateSystem_1();
	testRotateCoordinatesInCoordinateSystem_2();
}