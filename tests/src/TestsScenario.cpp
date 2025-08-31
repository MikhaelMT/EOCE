#pragma once

#include <gtest/gtest.h>
#include "Scenario.h"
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

class TestScenario : public ::testing::Test
{
protected:

	void testScenario()
	{
		ParseTXTBallistics ballistics;

		Scenario flyPast;
		ADSPWeaponSystem weaponSystem;
		UAV uav;
		InitialData initialData;

		///////////Исходные данные////////////

		/*auto start = std::chrono::high_resolution_clock::now();*/

		weaponSystem.externalBallisticsData = ballistics.GetBallisticsData();

		/*auto stop = std::chrono::high_resolution_clock::now();
		auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
		std::cout << "GetData = " << duration << '\n';*/

		weaponSystem.transform.position = glm::dvec3(-100.0, -30.0, -350.0);
		weaponSystem.transform.RotationToQuat(210, weaponSystem.transform.localAxisY);
		weaponSystem.smallArms.SetRateOfFire(800);

		/*auto start2 = std::chrono::high_resolution_clock::now();*/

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

		uav.SetFileName("MAVIC.gltf");
		uav.SetGeometryProperties(UAV::FileType::GLTF);
		uav.UpdateGeometry();

		InitialData::Coordinates coordinates;
		coordinates.height = 100;
		coordinates.parameter = 200;
		coordinates.range = 300;
		initialData.initVector.push_back(coordinates);

		coordinates.height = 200;
		coordinates.parameter = 300;
		coordinates.range = 400;
		initialData.initVector.push_back(coordinates);

		initialData.aimPoint = 12;
		initialData.simulationCount = 1000;
		initialData.burstLength = 25;
		initialData.ammoCapacity = 1000;
		initialData.linearVelocity = glm::dvec3(30, -20, -20);
		initialData.workTime = 2;

		//weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::withoutTracking;
		weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::tracking;
		
		/*auto start3 = std::chrono::high_resolution_clock::now();*/

		flyPast.FlyPast3D(weaponSystem, uav, initialData);

		/*auto stop3 = std::chrono::high_resolution_clock::now();
		auto duration3 = duration_cast<std::chrono::milliseconds>(stop3 - start3);
		std::cout << "StartCalculations = " << duration3 << '\n';*/
	}
};

TEST_F(TestScenario, FlyPast)
{
	testScenario();
}