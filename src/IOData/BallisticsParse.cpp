
#include "BallisticsParse.h"
#include <filesystem>
#include <fstream>

ExternalBallisticsData ParseTXTBallistics::GetBallisticsData()
{
	std::map<double, std::vector<ExternalBallisticsParameters>> externalBallisticsMap;
	QuadranglesCenterCloud quadranglesCenterCloud;
	ExternalBallisticsData externalBallisticsData;

	//Время полета пули
	double timeOfFlight;
	//Скорость пули
	double bulletSpeed;
	//Угол наклона траектории, первое значение - угол бросания
	double trajectoryInclinationAngle;
	//Угол пути (угол бокового отклонения)
	double deviationAngle;
	//Скорость вращения пули относительно оси X (какие-то странные числа в таблице?)
	double angularVelocityX;
	//Скорость вращения пули относительно оси Y
	double angularVelocityY;
	//Скорость вращения пули относительно оси Z
	double angularVelocityZ;
	//Углы нутации (?)
	double delta_1;
	double delta_2;
	double delta_3;
	//Координата X пули
	double x;
	//Координата Y пули
	double y;
	//Координата Z пули
	double z;

	std::filesystem::path currentFilePath = __FILE__;
	std::filesystem::path currentDirection = currentFilePath.parent_path().parent_path().parent_path();
	std::filesystem::path filesPath = currentDirection / "tests" / "src" / "Ballistics";

	for (const auto& txtFile : std::filesystem::directory_iterator(filesPath))
	{
		std::vector<ExternalBallisticsParameters> externalBallisticsVector;

		std::ifstream file(txtFile.path());
		if (file.is_open())
		{
			while (file >> timeOfFlight >> bulletSpeed >> trajectoryInclinationAngle >> deviationAngle >> angularVelocityX >> angularVelocityY >> angularVelocityZ >> delta_1 >> delta_2 >> delta_3 >> x >> y >> z)
			{

				static ExternalBallisticsParameters externalBallisticsParameters;

				externalBallisticsParameters.timeOfFlight = timeOfFlight;
				externalBallisticsParameters.bulletSpeed = bulletSpeed;
				externalBallisticsParameters.trajectoryInclinationAngle = trajectoryInclinationAngle * 180 / std::numbers::pi;
				externalBallisticsParameters.deviationAngle = deviationAngle;
				externalBallisticsParameters.angularVelocityX = angularVelocityX;
				externalBallisticsParameters.angularVelocityY = angularVelocityY;
				externalBallisticsParameters.angularVelocityZ = angularVelocityZ;
				externalBallisticsParameters.delta_1 = delta_1;
				externalBallisticsParameters.delta_2 = delta_2;
				externalBallisticsParameters.delta_3 = delta_3;
				externalBallisticsParameters.x = x;
				externalBallisticsParameters.y = y;
				externalBallisticsParameters.z = z;
				externalBallisticsVector.push_back(externalBallisticsParameters);
			}

			//Добавили и отсортировали траектории
			externalBallisticsMap.insert(std::make_pair(externalBallisticsVector[0].trajectoryInclinationAngle, externalBallisticsVector));
		}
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

	return externalBallisticsData;
}
