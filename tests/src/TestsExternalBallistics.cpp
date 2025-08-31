#include <gtest/gtest.h>

#include <filesystem>
#include <random>
#include <fstream>

#include "ExternalBallistics.h"

class TestExternalBallistics : public ::testing::Test {

protected:
	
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

		// Построили дерево
		eb.Build2DTree(quadranglesCenterCloud, 4, 2);

	}

	void testExternalBallistics1()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 579.73 , 10.51 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);
		
		EXPECT_EQ(interpolationData.isInterpolation, false);
		EXPECT_EQ(interpolationData.angles.first,  2.53);
		EXPECT_EQ(interpolationData.angles.second, 10.18);
		EXPECT_EQ(interpolationData.indices.first, 4);
		EXPECT_EQ(interpolationData.indices.second, 5);
	}

	void testExternalBallistics2()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 698.98 , 9.73 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, false);
		EXPECT_EQ(interpolationData.angles.first,  10.18);
		EXPECT_EQ(interpolationData.indices.first, 6);
		EXPECT_EQ(interpolationData.indices.second, 7);
	}

	void testExternalBallistics3()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 797.78 , 203.47 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first,  23.15);
		EXPECT_EQ(interpolationData.angles.second, 30.28);
		EXPECT_EQ(interpolationData.indices.first, 7);
		EXPECT_EQ(interpolationData.indices.second, 8);
	}

	void testExternalBallistics4()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 486.75 , 291.17 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first,  43.26);
		EXPECT_EQ(interpolationData.angles.second, 64.52);
		EXPECT_EQ(interpolationData.indices.first, 6);
		EXPECT_EQ(interpolationData.indices.second, 7);
	}

	void testExternalBallistics5()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = {  453.29, 350.99 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, false);
	}

	void testExternalBallistics6()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 884.12, 239.71 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, false);
	}

	void testExternalBallistics7()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 196.83 , 234.55 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 64.52);
		EXPECT_EQ(interpolationData.angles.second, 83.8);
		EXPECT_EQ(interpolationData.indices.first, 4);
		EXPECT_EQ(interpolationData.indices.second, 5);
	}

	void testExternalBallistics8()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 814.81 , 88.04 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 10.18);
		EXPECT_EQ(interpolationData.angles.second, 17.19);
		EXPECT_EQ(interpolationData.indices.first, 7);
		EXPECT_EQ(interpolationData.indices.second, 8);
	}

	void testExternalBallistics9()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 77.75, 337.19};

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, false);
	}

	void testExternalBallistics10()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 637.32 , 286.65 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 43.26);
		EXPECT_EQ(interpolationData.angles.second, 64.52);
		EXPECT_EQ(interpolationData.indices.first, 7);
		EXPECT_EQ(interpolationData.indices.second, 8);
	}

	void testExternalBallistics11()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 392.05 , 34.65 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 2.53);
		EXPECT_EQ(interpolationData.angles.second, 10.18);
		EXPECT_EQ(interpolationData.indices.first, 3);
		EXPECT_EQ(interpolationData.indices.second, 4);
	}

	void testExternalBallistics12()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 650.96 , 148.6 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 17.19);
		EXPECT_EQ(interpolationData.angles.second, 23.15);
		EXPECT_EQ(interpolationData.indices.first, 6);
		EXPECT_EQ(interpolationData.indices.second, 7);
	}

	void testExternalBallistics13()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 743.6 , 253.61 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 34.44);
		EXPECT_EQ(interpolationData.angles.second, 43.26);
		EXPECT_EQ(interpolationData.indices.first, 7);
		EXPECT_EQ(interpolationData.indices.second, 8);
	}

	void testExternalBallistics14()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 314.08 , 439.32 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, false);
	}

	void testExternalBallistics15()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 282.77 , 11.8 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 2.53);
		EXPECT_EQ(interpolationData.angles.second, 10.18);
		EXPECT_EQ(interpolationData.indices.first, 2);
		EXPECT_EQ(interpolationData.indices.second, 3);
	}

	void testExternalBallistics16()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 340.09 , 5.25 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.angles.first, 2.53);
		EXPECT_EQ(interpolationData.isInterpolation, false);
	}

	void testExternalBallistics17()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1271.46 , 209.59 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.angles.second, 30.28);
		EXPECT_EQ(interpolationData.isInterpolation, false);
	}

	void testExternalBallistics18()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 248.91 , 39.3 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 10.18);
		EXPECT_EQ(interpolationData.angles.second, 17.19);
		EXPECT_EQ(interpolationData.indices.first, 2);
		EXPECT_EQ(interpolationData.indices.second, 3);
	}

	void testExternalBallistics19()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 234.59 , 36.81 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 2.53);
		EXPECT_EQ(interpolationData.angles.second, 10.18);
		EXPECT_EQ(interpolationData.indices.first, 2);
		EXPECT_EQ(interpolationData.indices.second, 3);
	}

	void testExternalBallistics20()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1132.65 , 123.95 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 23.15);
		EXPECT_EQ(interpolationData.angles.second, 30.28);
		EXPECT_EQ(interpolationData.indices.first, 10);
		EXPECT_EQ(interpolationData.indices.second, 11);
	}

	void testExternalBallistics21()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 285.98 , 324.23 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 64.52);
		EXPECT_EQ(interpolationData.angles.second, 83.8);
		EXPECT_EQ(interpolationData.indices.first, 5);
		EXPECT_EQ(interpolationData.indices.second, 6);
	}

	void testExternalBallistics22()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1375.81 , 80.88 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 30.28);
		EXPECT_EQ(interpolationData.angles.second, 34.44);
		EXPECT_EQ(interpolationData.indices.first, 13);
		EXPECT_EQ(interpolationData.indices.second, 14);
	}

	void testExternalBallistics23()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 151.83 , 293.15 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 64.52);
		EXPECT_EQ(interpolationData.angles.second, 83.8);
		EXPECT_EQ(interpolationData.indices.first, 5);
		EXPECT_EQ(interpolationData.indices.second, 6);
	}

	void testExternalBallistics24()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1169.95 , 156.24 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 23.15);
		EXPECT_EQ(interpolationData.angles.second, 30.28);
		EXPECT_EQ(interpolationData.indices.first, 10);
		EXPECT_EQ(interpolationData.indices.second, 11);
	}

	void testExternalBallistics25()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 528.5 , 281.86 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 34.44);
		EXPECT_EQ(interpolationData.angles.second, 43.26);
		EXPECT_EQ(interpolationData.indices.first, 6);
		EXPECT_EQ(interpolationData.indices.second, 7);
	}

	void testExternalBallistics26()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 18.76, 29.8 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first,  43.26);
		EXPECT_EQ(interpolationData.angles.second, 64.52);
		EXPECT_EQ(interpolationData.indices.first, 0);
		EXPECT_EQ(interpolationData.indices.second, 1);
	}

	void testExternalBallistics27()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 7.4 , 61.37 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 64.52);
		EXPECT_EQ(interpolationData.angles.second, 83.8);
		EXPECT_EQ(interpolationData.indices.first, 0);
		EXPECT_EQ(interpolationData.indices.second, 1);
	}

	void testExternalBallistics28()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 134.81 , 231.24 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first,   64.52);
		EXPECT_EQ(interpolationData.angles.second,  83.8);
		EXPECT_EQ(interpolationData.indices.first,  3);
		EXPECT_EQ(interpolationData.indices.second, 4);
	}

	void testExternalBallistics29()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 0 , 0 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.indices.first, 0);
		EXPECT_EQ(interpolationData.indices.second, 1);
	}

	void testExternalBallistics30()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 879.11 , 221.18 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 30.28);
		EXPECT_EQ(interpolationData.angles.second, 34.44);
		EXPECT_EQ(interpolationData.indices.first, 8);
		EXPECT_EQ(interpolationData.indices.second, 9);
	}

	void testExternalBallistics31()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 461.11 , 329.01 };

		auto centers = eb.FindNearestCenters(externalBallisticsData, pointCoordinates, 2);
		auto interpolationData = eb.FindTrajectoriesInterpolationData(centers, externalBallisticsData, pointCoordinates);

		EXPECT_EQ(interpolationData.isInterpolation, true);
		EXPECT_EQ(interpolationData.angles.first, 43.26);
		EXPECT_EQ(interpolationData.angles.second, 64.52);
		EXPECT_EQ(interpolationData.indices.first, 6);
		EXPECT_EQ(interpolationData.indices.second, 7);
	}



	void testFlightTimeInterpolation1()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 579.73, 10.51 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		
		EXPECT_TRUE(!time.has_value());
		EXPECT_EQ(eb.GetNearestThrowAngle(), 10.18);
	}

	void testFlightTimeInterpolation2()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 698.98 , 9.73 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_TRUE(!time.has_value());
	}

	void testFlightTimeInterpolation3()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 797.78 , 203.47 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 7.6, 0.2);
	}

	void testFlightTimeInterpolation4()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 486.75 , 291.17 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);
		
		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}
		
		EXPECT_NEAR(*time, 6.5, 0.3);
	}

	void testFlightTimeInterpolation5()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 453.29, 350.99 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_TRUE(!time.has_value());
		EXPECT_EQ(eb.GetNearestThrowAngle(), 64.52);
	}

	void testFlightTimeInterpolation6()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 884.12, 239.71 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_TRUE(!time.has_value());
		EXPECT_EQ(eb.GetNearestThrowAngle(), 34.44);
	}

	void testFlightTimeInterpolation7()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 196.83 , 234.55 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 4.2, 0.1);
	}

	void testFlightTimeInterpolation8()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 814.81 , 88.04 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 7.15, 0.2);
	}

	void testFlightTimeInterpolation9()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 77.75, 337.19 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_TRUE(!time.has_value());
		EXPECT_EQ(eb.GetNearestThrowAngle(), 83.8);
	}

	void testFlightTimeInterpolation10()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 637.32 , 286.65 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
		/*	std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 7.6, 0.2);
	}

	void testFlightTimeInterpolation11()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 392.05 , 34.65 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 3.25, 0.2);
	}

	void testFlightTimeInterpolation12()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 650.96 , 148.6 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			//std::string path = "InterpolatedTrajectory.txt";

			//std::ofstream file;
			//file.open(path, std::ofstream::app);

			//for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			//{
			//	file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			//}

			//file.close();
		}

		EXPECT_NEAR(*time, 6, 0.1);
	}

	void testFlightTimeInterpolation13()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 743.6 , 253.61 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();
		}

		EXPECT_NEAR(*time, 7.8, 0.2);
	}

	void testFlightTimeInterpolation14()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 314.08, 439.32 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_TRUE(!time.has_value());
	}

	void testFlightTimeInterpolation15()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 282.77 , 11.8 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();
		}

		EXPECT_NEAR(*time, 2.35, 0.01);
	}

	void testFlightTimeInterpolation16()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 340.09 , 5.25 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_TRUE(!time.has_value());
		//EXPECT_EQ(eb.GetNearestThrowAngle(), 2.53);
	}

	void testFlightTimeInterpolation17()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1271.46 , 209.59 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_TRUE(!time.has_value());
		EXPECT_EQ(eb.GetNearestThrowAngle(), 30.28);
	}

	void testFlightTimeInterpolation18()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 248.91 , 39.3 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 2.1, 0.1);
	}

	void testFlightTimeInterpolation19()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 234.59 , 36.81 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);
		
		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}
		
		EXPECT_NEAR(*time, 2.1, 0.2);
	}

	void testFlightTimeInterpolation20()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1132.65 , 123.95 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 10.5, 0.1);
	}

	void testFlightTimeInterpolation21()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 285.98 , 324.23 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*	std::string path = "InterpolatedTrajectory.txt";

				std::ofstream file;
				file.open(path, std::ofstream::app);

				for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
				{
					file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
				}

				file.close();*/
		}

		EXPECT_NEAR(*time, 6, 0.1);
	}

	void testFlightTimeInterpolation22()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1375.81 , 80.88 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 13, 0.2);
	}

	void testFlightTimeInterpolation23()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 151.83 , 293.15 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();
		}

		EXPECT_NEAR(*time, 5.1, 0.1);
	}

	void testFlightTimeInterpolation24()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 1169.95 , 156.24 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 11, 0.01);
	}

	void testFlightTimeInterpolation25()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 528.5 , 281.86 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
		/*	std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 6.6, 0.2);
	}

	void testFlightTimeInterpolation26()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 18.76, 29.8 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 0.5, 0.1);
	}

	void testFlightTimeInterpolation27()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 7.4, 61.37 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);

		/*	std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 1, 0.001);
	}

	void testFlightTimeInterpolation28()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 134.81 , 231.24 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}*/

			//file.close();
		}

		EXPECT_NEAR(*time, 4.0, 0.001);
	}

	void testFlightTimeInterpolation29()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 0 , 0 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 0, 0.0001);
	}

	void testFlightTimeInterpolation30()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 879.11 , 221.18 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
			/*std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 8.8, 0.2);
	}

	void testFlightTimeInterpolation31()
	{
		//Положение точки в координатах XY 
		glm::dvec2 pointCoordinates = { 461.11 , 329.01 };

		std::optional<double> time = eb.FindFlightTimeToPoint(externalBallisticsData, pointCoordinates);

		if (time != std::nullopt)
		{
			struct InterpolatedTrajectoryParameters;

			interpolatedTrajectoryMap = eb.FindInterpolatedTrajectoryParams(externalBallisticsMap);
		/*	std::string path = "InterpolatedTrajectory.txt";

			std::ofstream file;
			file.open(path, std::ofstream::app);

			for (size_t index = 0; index != interpolatedTrajectoryMap.begin()->second.size(); ++index)
			{
				file << interpolatedTrajectoryMap.begin()->second[index].x << " " << interpolatedTrajectoryMap.begin()->second[index].y << std::endl;
			}

			file.close();*/
		}

		EXPECT_NEAR(*time, 7, 0.1);
	}


	private:

	ExternalBallistics eb;
	std::vector<ExternalBallisticsParameters> externalBallisticsVector;
	QuadranglesCenterCloud quadranglesCenterCloud;
	std::map<double, std::vector<ExternalBallisticsParameters>> externalBallisticsMap;
	ExternalBallisticsData externalBallisticsData;

	//Убрать в тело тестов
	std::map<double, std::vector<InterpolatedTrajectoryParameters>> interpolatedTrajectoryMap;
};

TEST_F(TestExternalBallistics, testFindInterpolationData)
{
	GetData();
	testExternalBallistics1();
	testExternalBallistics2();
	testExternalBallistics3();
	testExternalBallistics4();
	testExternalBallistics5();
	testExternalBallistics6();
	testExternalBallistics7();
	testExternalBallistics8();
	testExternalBallistics9();
	testExternalBallistics10();
	testExternalBallistics11();
	testExternalBallistics12();
	testExternalBallistics13();
	testExternalBallistics14();
	testExternalBallistics15();
	testExternalBallistics16();
	testExternalBallistics17();
	testExternalBallistics18();
	testExternalBallistics19();
	testExternalBallistics20();
	testExternalBallistics21();
	testExternalBallistics22();
	testExternalBallistics23();
	testExternalBallistics24();
	testExternalBallistics25();
	testExternalBallistics26();
	testExternalBallistics27();
	testExternalBallistics28();
	testExternalBallistics29();
	testExternalBallistics30();
	testExternalBallistics31();
};

TEST_F(TestExternalBallistics, testFindInterpolatedFlightTime)
{
	GetData();
	testFlightTimeInterpolation1();
	testFlightTimeInterpolation2();
	testFlightTimeInterpolation3();
	testFlightTimeInterpolation4();
	testFlightTimeInterpolation5();
	testFlightTimeInterpolation6();
	testFlightTimeInterpolation7();
	testFlightTimeInterpolation8();
	testFlightTimeInterpolation9();
	testFlightTimeInterpolation10();
	testFlightTimeInterpolation11();
	testFlightTimeInterpolation12();
	testFlightTimeInterpolation13();
	testFlightTimeInterpolation14();
	testFlightTimeInterpolation15();
	testFlightTimeInterpolation16();
	testFlightTimeInterpolation17();
	testFlightTimeInterpolation18();
	testFlightTimeInterpolation19();
	testFlightTimeInterpolation20();
	testFlightTimeInterpolation21();
	testFlightTimeInterpolation22();
	testFlightTimeInterpolation23();
	testFlightTimeInterpolation24();
	testFlightTimeInterpolation25();
	testFlightTimeInterpolation26();
	testFlightTimeInterpolation27();
	testFlightTimeInterpolation28();
	testFlightTimeInterpolation29();
	testFlightTimeInterpolation30();
	testFlightTimeInterpolation31();
}

