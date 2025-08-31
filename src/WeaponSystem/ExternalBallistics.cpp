#include "ExternalBallistics.h"
#include "ShootingModel.h"
#include "logger.h"

double ExternalBallistics::GetNearestThrowAngle()
{
	return secondTrajectoryAngle;
}

void ExternalBallistics::Build2DTree(const QuadranglesCenterCloud& quadranglesCenterCloud, int leavesNumber, int spaceDimention)
{
	//Заполнение K-D дерева
	auto newTree = std::make_shared<KDTree>(spaceDimention, quadranglesCenterCloud, nanoflann::KDTreeSingleIndexAdaptorParams(leavesNumber));
	newTree->buildIndex();
	kdtree = newTree;
}

std::multimap<double, ExternalBallistics::CentersParameters> ExternalBallistics::FindNearestCenters(ExternalBallisticsData& externalBallisticsData, glm::dvec2 pointCoordinates2D, size_t numberOfResults)
{
	std::multimap<double, CentersParameters> nearestPoints;
	CentersParameters pointsCoordinates;

	//Число результатов
	std::vector<size_t> resultsIndices(numberOfResults);
	//Квадрат дистанции до точки
	std::vector<double> outDistanceSquareRoot(numberOfResults);
	//Перевод типа данных для метода findNeighbors
	double queryPoint[2] = {pointCoordinates2D.x, pointCoordinates2D.y};

	nanoflann::KNNResultSet<double> resultSet(numberOfResults);
	resultSet.init(resultsIndices.data(), outDistanceSquareRoot.data());
	kdtree->findNeighbors(resultSet, queryPoint, nanoflann::SearchParameters(64));

	for (size_t index = 0; index < numberOfResults; ++index)
	{
		std::vector<double> points;

		if (resultsIndices[index] < externalBallisticsData.quadranglesCenterCloud.coordinates.size())
		{
			pointsCoordinates.x = externalBallisticsData.quadranglesCenterCloud.coordinates[resultsIndices[index]].first;
			pointsCoordinates.y = externalBallisticsData.quadranglesCenterCloud.coordinates[resultsIndices[index]].second;

			pointsCoordinates.firstIndex = externalBallisticsData.quadranglesCenterCloud.indices[resultsIndices[index]].first;
			pointsCoordinates.secondIndex = externalBallisticsData.quadranglesCenterCloud.indices[resultsIndices[index]].second;

			pointsCoordinates.firstAngle = externalBallisticsData.quadranglesCenterCloud.throwAngles[resultsIndices[index]].first;
			pointsCoordinates.secondAngle = externalBallisticsData.quadranglesCenterCloud.throwAngles[resultsIndices[index]].second;

			nearestPoints.insert(std::make_pair(externalBallisticsData.quadranglesCenterCloud.throwAngles[resultsIndices[index]].first, pointsCoordinates));
		}

		else
		{
			throw std::logic_error("Index of nearest point out of range");
		}
	}
	return nearestPoints;
} 

double ExternalBallistics::CrossProduct(const glm::dvec2& fisrtPoint, const glm::dvec2& secondPoint)
{
	return (fisrtPoint.x * secondPoint.y - fisrtPoint.y * secondPoint.x);
}

bool ExternalBallistics::IsPointInTriangle(glm::dvec2& pointCoordinates2D, glm::dvec2& firstTrajectoryPoint, glm::dvec2& secondTrajectoryPoint, glm::dvec2& thirdTrajectoryPoint)
{
	std::multimap <double, double> mapValue;

	double firstCross  = CrossProduct({secondTrajectoryPoint.x - firstTrajectoryPoint.x, secondTrajectoryPoint.y - firstTrajectoryPoint.y },
		                              { pointCoordinates2D.x - firstTrajectoryPoint.x, pointCoordinates2D.y - firstTrajectoryPoint.y });
	double secondCross = CrossProduct({ thirdTrajectoryPoint.x - secondTrajectoryPoint.x, thirdTrajectoryPoint.y - secondTrajectoryPoint.y },
		                              { pointCoordinates2D.x - secondTrajectoryPoint.x, pointCoordinates2D.y - secondTrajectoryPoint.y });
	double thirdCross  = CrossProduct({ firstTrajectoryPoint.x - thirdTrajectoryPoint.x, firstTrajectoryPoint.y - thirdTrajectoryPoint.y },
		                              { pointCoordinates2D.x - thirdTrajectoryPoint.x, pointCoordinates2D.y - thirdTrajectoryPoint.y });
	
	// Если точка лежит на грани или на вершине, то значения могут быть ошибочно околонулевыми, это нужно исправить
	mapValue.insert(std::make_pair(abs(firstCross),  firstCross));
	mapValue.insert(std::make_pair(abs(secondCross), secondCross));
	mapValue.insert(std::make_pair(abs(thirdCross),  thirdCross));

	double maxValue    = mapValue.rbegin()->first;
	double middleValue = std::next(mapValue.begin())->first;
	double minValue    = mapValue.begin()->first;

	if (abs(middleValue) / abs(maxValue) < 0.001)
	{
		std::next(mapValue.begin())->second = 0;
	}

	if (abs(minValue) / abs(maxValue) < 0.001)
	{
		mapValue.begin()->second = 0;
	}

	return (mapValue.begin()->second >= 0 && mapValue.rbegin()->second >= 0 && std::next(mapValue.begin())->second >= 0) || 
		   (mapValue.begin()->second <= 0 && mapValue.rbegin()->second <= 0 && std::next(mapValue.begin())->second <= 0);
}

bool ExternalBallistics::IsPointInQuadrilateral(glm::dvec2& pointCoordinates2D, glm::dvec2& firstTrajectoryPoint, glm::dvec2& secondTrajectoryPoint, glm::dvec2& thirdTrajectoryPoint, glm::dvec2& fourthTrajectoryPoint)
{
	return IsPointInTriangle(pointCoordinates2D, firstTrajectoryPoint, secondTrajectoryPoint, thirdTrajectoryPoint) ||
		   IsPointInTriangle(pointCoordinates2D, firstTrajectoryPoint, thirdTrajectoryPoint, fourthTrajectoryPoint);
}

void  ExternalBallistics::EnumerationOfQuadrangles(size_t newFirstIndex, std::pair<double, double> newAngles, glm::dvec2& pointCoordinates2D, std::map<double, std::vector<ExternalBallisticsParameters>>& externalBallisticsMap)
{
	for (size_t indexNumber = 1; indexNumber < 4; ++indexNumber)
	{
		if ((newFirstIndex < (externalBallisticsMap.find(newAngles.first)->second).size() - 1) && (newFirstIndex < (externalBallisticsMap.find(newAngles.second)->second).size() - 1))
		{
			size_t newSecondIndex = newFirstIndex + 1;

			glm::dvec2 firstTrajectoryFirstCoordinate =   { externalBallisticsMap.find(newAngles.first)->second[newFirstIndex].x,   externalBallisticsMap.find(newAngles.first)->second[newFirstIndex].y };
			glm::dvec2 firstTrajectorySecondCoordinate =  { externalBallisticsMap.find(newAngles.first)->second[newSecondIndex].x,  externalBallisticsMap.find(newAngles.first)->second[newSecondIndex].y };
			glm::dvec2 secondTrajectoryFirstCoordinate =  { externalBallisticsMap.find(newAngles.second)->second[newFirstIndex].x,  externalBallisticsMap.find(newAngles.second)->second[newFirstIndex].y };
			glm::dvec2 secondTrajectorySecondCoordinate = { externalBallisticsMap.find(newAngles.second)->second[newSecondIndex].x, externalBallisticsMap.find(newAngles.second)->second[newSecondIndex].y };

			if (!IsPointInQuadrilateral(pointCoordinates2D, firstTrajectoryFirstCoordinate, secondTrajectoryFirstCoordinate, secondTrajectorySecondCoordinate, firstTrajectorySecondCoordinate))
			{
				++newFirstIndex;
				continue;
			}

			else
			{
				parameters.isInterpolation = true;
				parameters.angles = std::make_pair(newAngles.first, newAngles.second);
				parameters.indices = std::make_pair(newFirstIndex, newSecondIndex);

			}
		}

		else
		{
			++newFirstIndex;
			continue;
		}
	}
}

ExternalBallistics::InterpolationData ExternalBallistics::FindTrajectoriesInterpolationData(std::multimap<double, ExternalBallistics::CentersParameters>& centersParameters, ExternalBallisticsData& externalBallisticsData, glm::dvec2& pointCoordinates2D)
{
	//По умолчанию ставим стасус "нельзя интерполировать"
	parameters.isInterpolation = false;

	firstTrajectoryAngle  = centersParameters.begin()->second.firstAngle;
	secondTrajectoryAngle = centersParameters.begin()->second.secondAngle;

	double firstIndex  = centersParameters.begin()->second.firstIndex;
	double secondIndex = centersParameters.begin()->second.secondIndex;

	double secondIterator;

	glm::dvec2 firstTrajectoryFirstCoordinate =   { externalBallisticsData.externalBallisticsMap.find(firstTrajectoryAngle)->second[firstIndex].x,   externalBallisticsData.externalBallisticsMap.find(firstTrajectoryAngle)->second[firstIndex].y };
	glm::dvec2 firstTrajectorySecondCoordinate =  { externalBallisticsData.externalBallisticsMap.find(firstTrajectoryAngle)->second[secondIndex].x,  externalBallisticsData.externalBallisticsMap.find(firstTrajectoryAngle)->second[secondIndex].y };
	glm::dvec2 secondTrajectoryFirstCoordinate =  { externalBallisticsData.externalBallisticsMap.find(secondTrajectoryAngle)->second[firstIndex].x,  externalBallisticsData.externalBallisticsMap.find(secondTrajectoryAngle)->second[firstIndex].y };
	glm::dvec2 secondTrajectorySecondCoordinate = { externalBallisticsData.externalBallisticsMap.find(secondTrajectoryAngle)->second[secondIndex].x, externalBallisticsData.externalBallisticsMap.find(secondTrajectoryAngle)->second[secondIndex].y };

	// Если точка не в квадрате, то проверяем 8 соседних квадратов
	if (!IsPointInQuadrilateral(pointCoordinates2D, firstTrajectoryFirstCoordinate, secondTrajectoryFirstCoordinate, secondTrajectorySecondCoordinate, firstTrajectorySecondCoordinate))
	{
		auto firstIterator = externalBallisticsData.externalBallisticsMap.find(firstTrajectoryAngle);
		auto secondIterator = externalBallisticsData.externalBallisticsMap.find(secondTrajectoryAngle);

		// Начинаем с низа
		// Если есть углы выше и ниже
		if (firstIterator != externalBallisticsData.externalBallisticsMap.begin() && secondIterator != --externalBallisticsData.externalBallisticsMap.end())
		{
			auto newFirstIterator = std::prev(firstIterator);

			for (size_t angleNumber = 1; angleNumber < 4; ++angleNumber)
			{
				auto newSecondIterator = std::next(newFirstIterator);

				double newFirstAngle = newFirstIterator->first;
				double newSecondAngle = newSecondIterator->first;

				size_t newFirstIndex = firstIndex - 1;

				EnumerationOfQuadrangles(newFirstIndex, std::make_pair(newFirstAngle, newSecondAngle), pointCoordinates2D, externalBallisticsData.externalBallisticsMap);

				if (parameters.isInterpolation != true)
				{
					++newFirstIterator;
					continue;
				}

				else
				{
					break;
				}
			}
		}

		//Если есть значения только ниже
		else if (firstIterator != externalBallisticsData.externalBallisticsMap.begin() && secondIterator == --externalBallisticsData.externalBallisticsMap.end())
		{
			auto newFirstIterator = firstIterator;

			for (size_t angleNumber = 3; angleNumber > 1; --angleNumber)
			{
				auto newSecondIterator = std::next(newFirstIterator);

				double newFirstAngle = newFirstIterator->first;
				double newSecondAngle = newSecondIterator->first;

				size_t newFirstIndex = firstIndex - 1;

				EnumerationOfQuadrangles(newFirstIndex, std::make_pair(newFirstAngle, newSecondAngle), pointCoordinates2D, externalBallisticsData.externalBallisticsMap);

				if (parameters.isInterpolation != true)
				{
					--newFirstIterator;
					continue;
				}

				else
				{
					break;
				}
			}
		}

		//Если есть значения только выше
		else if (firstIterator == externalBallisticsData.externalBallisticsMap.begin() && secondIterator != --externalBallisticsData.externalBallisticsMap.end())
		{
			auto newFirstIterator = firstIterator;

			for (size_t angleNumber = 1; angleNumber < 3; ++angleNumber)
			{
				auto newSecondIterator = std::next(newFirstIterator);

				double newFirstAngle = newFirstIterator->first;
				double newSecondAngle = newSecondIterator->first;

				size_t newFirstIndex = firstIndex - 1;

				EnumerationOfQuadrangles(newFirstIndex, std::make_pair(newFirstAngle, newSecondAngle), pointCoordinates2D, externalBallisticsData.externalBallisticsMap);

				if (parameters.isInterpolation != true)
				{
					newFirstIterator++;
					continue;
				}

				else
				{
					break;
				}
			}
		}

		if (parameters.isInterpolation != true)
		{
			parameters.isInterpolation = false;
			parameters.angles = std::make_pair(firstTrajectoryAngle, secondTrajectoryAngle);
			parameters.indices = std::make_pair(firstIndex, secondIndex);
		}
	}

	else
	{

		parameters.isInterpolation = true;
		parameters.angles = std::make_pair(firstTrajectoryAngle, secondTrajectoryAngle);
		parameters.indices = std::make_pair(firstIndex, secondIndex);
	}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	// Если через K-D дерево центр определился криво (а такое может быть), то отчаянно пытаемся найти положение точки по двум другим углам

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if (parameters.isInterpolation != true)
	{
		double firstAngle = centersParameters.rbegin()->second.firstAngle;
		double secondAngle = centersParameters.rbegin()->second.secondAngle;

		double firstIndex = centersParameters.rbegin()->second.firstIndex;
		double secondIndex = centersParameters.rbegin()->second.secondIndex;

		double secondIterator;

		glm::dvec2 firstTrajectoryFirstCoordinate =   { externalBallisticsData.externalBallisticsMap.find(firstAngle)->second[firstIndex].x,   externalBallisticsData.externalBallisticsMap.find(firstAngle)->second[firstIndex].y };
		glm::dvec2 firstTrajectorySecondCoordinate =  { externalBallisticsData.externalBallisticsMap.find(firstAngle)->second[secondIndex].x,  externalBallisticsData.externalBallisticsMap.find(firstAngle)->second[secondIndex].y };
		glm::dvec2 secondTrajectoryFirstCoordinate =  { externalBallisticsData.externalBallisticsMap.find(secondAngle)->second[firstIndex].x,  externalBallisticsData.externalBallisticsMap.find(secondAngle)->second[firstIndex].y };
		glm::dvec2 secondTrajectorySecondCoordinate = { externalBallisticsData.externalBallisticsMap.find(secondAngle)->second[secondIndex].x, externalBallisticsData.externalBallisticsMap.find(secondAngle)->second[secondIndex].y };

		// Если точка не в квадрате, то проверяем 8 соседних квадратов
		if (!IsPointInQuadrilateral(pointCoordinates2D, firstTrajectoryFirstCoordinate, secondTrajectoryFirstCoordinate, secondTrajectorySecondCoordinate, firstTrajectorySecondCoordinate))
		{
			auto firstIterator = externalBallisticsData.externalBallisticsMap.find(firstAngle);
			auto secondIterator = externalBallisticsData.externalBallisticsMap.find(secondAngle);

			// Начинаем с низа
			// Если есть углы выше и ниже
			if (firstIterator != externalBallisticsData.externalBallisticsMap.begin() && secondIterator != --externalBallisticsData.externalBallisticsMap.end())
			{
				auto newFirstIterator = std::prev(firstIterator);

				for (size_t angleNumber = 1; angleNumber < 4; ++angleNumber)
				{
					auto newSecondIterator = std::next(newFirstIterator);

					double newFirstAngle = newFirstIterator->first;
					double newSecondAngle = newSecondIterator->first;

					size_t newFirstIndex = firstIndex - 1;

					EnumerationOfQuadrangles(newFirstIndex, std::make_pair(newFirstAngle, newSecondAngle), pointCoordinates2D, externalBallisticsData.externalBallisticsMap);

					if (parameters.isInterpolation != true)
					{
						++newFirstIterator;
						continue;
					}

					else
					{
						break;
					}
				}
			}

			//Если есть значения только ниже
			else if (firstIterator != externalBallisticsData.externalBallisticsMap.begin() && secondIterator == --externalBallisticsData.externalBallisticsMap.end())
			{
				auto newFirstIterator = firstIterator;

				for (size_t angleNumber = 3; angleNumber > 1; --angleNumber)
				{
					auto newSecondIterator = std::next(newFirstIterator);

					double newFirstAngle = newFirstIterator->first;
					double newSecondAngle = newSecondIterator->first;

					size_t newFirstIndex = firstIndex - 1;

					EnumerationOfQuadrangles(newFirstIndex, std::make_pair(newFirstAngle, newSecondAngle), pointCoordinates2D, externalBallisticsData.externalBallisticsMap);

					if (parameters.isInterpolation != true)
					{
						--newFirstIterator;
						continue;
					}

					else
					{
						break;
					}
				}
			}

			//Если есть значения только выше
			else if (firstIterator == externalBallisticsData.externalBallisticsMap.begin() && secondIterator != --externalBallisticsData.externalBallisticsMap.end())
			{
				auto newFirstIterator = firstIterator;

				for (size_t angleNumber = 1; angleNumber < 3; ++angleNumber)
				{
					auto newSecondIterator = std::next(newFirstIterator);

					double newFirstAngle = newFirstIterator->first;
					double newSecondAngle = newSecondIterator->first;

					size_t newFirstIndex = firstIndex - 1;

					EnumerationOfQuadrangles(newFirstIndex, std::make_pair(newFirstAngle, newSecondAngle), pointCoordinates2D, externalBallisticsData.externalBallisticsMap);

					if (parameters.isInterpolation != true)
					{
						newFirstIterator++;
						continue;
					}

					else
					{
						break;
					}
				}
			}

			if (parameters.isInterpolation != true)
			{
				parameters.isInterpolation = false;

				double firstAngle = centersParameters.begin()->second.firstAngle;
				double secondAngle = centersParameters.begin()->second.secondAngle;

				double firstIndex = centersParameters.begin()->second.firstIndex;
				double secondIndex = centersParameters.begin()->second.secondIndex;

				parameters.angles = std::make_pair(firstAngle, secondAngle);
				parameters.indices = std::make_pair(firstIndex, secondIndex);
			}
		}

		else
		{
			parameters.isInterpolation = true;
			parameters.angles = std::make_pair(firstAngle, secondAngle);
			parameters.indices = std::make_pair(firstIndex, secondIndex);
		}
	}

	return parameters;
}

glm::dvec2 ExternalBallistics::FindPointAlongTimeSegment(glm::dvec2 firstPointCoordinates, glm::dvec2 secondPointCoordinates, double distance)
{
	return (firstPointCoordinates + glm::normalize(secondPointCoordinates - firstPointCoordinates) * distance);
}

glm::dvec2 ExternalBallistics::FindPointAlongCoordinateSegment(glm::dvec2& pointCoordinates2D, glm::dvec2 pointCoordinatesAlongFirstTrajectory, glm::dvec2 pointCoordinatesAlongSecondTrajectory)
{
	double segmentLengthSquared = glm::dot(pointCoordinatesAlongSecondTrajectory - pointCoordinatesAlongFirstTrajectory, pointCoordinatesAlongSecondTrajectory - pointCoordinatesAlongFirstTrajectory);

	// Вектор от начала отрезка до точки
	glm::dvec2 pointToStart = pointCoordinates2D - pointCoordinatesAlongFirstTrajectory;

	//Параметр проекции точки на прямую, содержащую отрезок
	coordinateInterpolationCoefficient = glm::dot(pointToStart, pointCoordinatesAlongSecondTrajectory - pointCoordinatesAlongFirstTrajectory) / segmentLengthSquared;

	//Ограничиваем значение, чтобы оно было на отрезке
	coordinateInterpolationCoefficient = std::clamp(coordinateInterpolationCoefficient, 0.0, 1.0);

	//Ближайшая точка на отрезке
	glm::dvec2 closestPoint = pointCoordinatesAlongFirstTrajectory + coordinateInterpolationCoefficient * (pointCoordinatesAlongSecondTrajectory - pointCoordinatesAlongFirstTrajectory);

	return closestPoint;
}

std::optional<double> ExternalBallistics::FindFlightTimeToPoint(ExternalBallisticsData& externalBallisticsData, glm::dvec2& pointCoordinates2D)
{

	//Коэффициент интерполяции, по которому находится промежуточное время
	double timeInterpolationCoefficient;

	Logger::writeLog("ShootingModel::FindHitPoint100M3D is running", spdlog::level::info);

	auto centersQuadranglesCoordinates = FindNearestCenters(externalBallisticsData, pointCoordinates2D, 2);
	auto interpolationData = FindTrajectoriesInterpolationData(centersQuadranglesCoordinates, externalBallisticsData, pointCoordinates2D);
	
		//Если нельзя интреполировать, то возвращаем пустое значение времени полета
	if (!interpolationData.isInterpolation)
	{
		return std::nullopt;
	}

	//Откладываем вдоль отрезка верхней траектории точку по длине расстояния от начала отрезка до искомой точки pointCoordinates
	glm::dvec2 secondTrajectoryFirstPoint = { externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.second)->second[interpolationData.indices.first].x,   externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.second)->second[interpolationData.indices.first].y };
	glm::dvec2 secondTrajectorySecondPoint = { externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.second)->second[interpolationData.indices.second].x, externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.second)->second[interpolationData.indices.second].y };
	double secondTrajectoryDistance = glm::distance(secondTrajectoryFirstPoint, pointCoordinates2D);
	pointCoordinatesAlongSecondTrajectory = FindPointAlongTimeSegment(secondTrajectoryFirstPoint, secondTrajectorySecondPoint, secondTrajectoryDistance);

	glm::dvec2 firstTrajectoryFirstPoint =  { externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.first].x,  externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.first].y };
	glm::dvec2 firstTrajectorySecondPoint = { externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.second].x, externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.second].y };
	
	firstTrajectoryAngle =  externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->first;
	secondTrajectoryAngle = externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.second)->first;

	double firstTrajectorydistance;

	//Если точка отложена за отрезком, тогда берем нижнюю траекторию
	if (!(glm::distance(secondTrajectoryFirstPoint, pointCoordinatesAlongSecondTrajectory) <= glm::distance(secondTrajectoryFirstPoint, secondTrajectorySecondPoint)))
	{

		firstTrajectorydistance = glm::distance(firstTrajectoryFirstPoint, pointCoordinates2D);
		pointCoordinatesAlongFirstTrajectory = FindPointAlongTimeSegment(firstTrajectoryFirstPoint, firstTrajectorySecondPoint, firstTrajectorydistance);

		timeInterpolationCoefficient = glm::distance(firstTrajectoryFirstPoint, pointCoordinatesAlongFirstTrajectory) / glm::distance(firstTrajectoryFirstPoint, firstTrajectorySecondPoint);

		secondTrajectoryDistance = glm::distance(secondTrajectoryFirstPoint, secondTrajectorySecondPoint) * timeInterpolationCoefficient;
		pointCoordinatesAlongSecondTrajectory = FindPointAlongTimeSegment(secondTrajectoryFirstPoint, secondTrajectorySecondPoint, secondTrajectoryDistance);
	}

	//Если нет, то оставляем верхнюю траекторию
	else
	{
		timeInterpolationCoefficient = glm::distance(secondTrajectoryFirstPoint, pointCoordinatesAlongSecondTrajectory) / glm::distance(secondTrajectoryFirstPoint, secondTrajectorySecondPoint);

		firstTrajectorydistance = glm::distance(firstTrajectoryFirstPoint, firstTrajectorySecondPoint) * timeInterpolationCoefficient;
		pointCoordinatesAlongFirstTrajectory = FindPointAlongTimeSegment(firstTrajectoryFirstPoint, firstTrajectorySecondPoint, firstTrajectorydistance);
	}

	glm::dvec2 nearestPointAlongCoordinateSegment = FindPointAlongCoordinateSegment(pointCoordinates2D, pointCoordinatesAlongFirstTrajectory, pointCoordinatesAlongSecondTrajectory);
	double distanceToPoint = glm::distance(nearestPointAlongCoordinateSegment, pointCoordinates2D);

	//Если отрезок не пересекает точку, то двигаем его вперед по координате x
	if (distanceToPoint > 0.001)
	{
		secondTrajectoryDistance = secondTrajectoryDistance + glm::distance(pointCoordinates2D, nearestPointAlongCoordinateSegment);
		pointCoordinatesAlongSecondTrajectory = FindPointAlongTimeSegment(secondTrajectoryFirstPoint, secondTrajectorySecondPoint, secondTrajectoryDistance);

		timeInterpolationCoefficient = glm::distance(secondTrajectoryFirstPoint, pointCoordinatesAlongSecondTrajectory) / glm::distance(secondTrajectoryFirstPoint, secondTrajectorySecondPoint);

		firstTrajectorydistance = glm::distance(firstTrajectoryFirstPoint, firstTrajectorySecondPoint) * timeInterpolationCoefficient;
		pointCoordinatesAlongFirstTrajectory = FindPointAlongTimeSegment(firstTrajectoryFirstPoint, firstTrajectorySecondPoint, firstTrajectorydistance);

		nearestPointAlongCoordinateSegment = FindPointAlongCoordinateSegment(pointCoordinates2D, pointCoordinatesAlongFirstTrajectory, pointCoordinatesAlongSecondTrajectory);
		double newDistanceToPoint = glm::distance(nearestPointAlongCoordinateSegment, pointCoordinates2D);
		
		// Смотрим, в правильном ли направлении мы двигаем отрезок
		// Дистанция увеличилась, значит нужно двигаться назад по координате x
		if (newDistanceToPoint >= distanceToPoint)
		{
			while (newDistanceToPoint > 0.001)
			{
				distanceToPoint = newDistanceToPoint;
				secondTrajectoryDistance = secondTrajectoryDistance - glm::distance(pointCoordinates2D, nearestPointAlongCoordinateSegment);
				pointCoordinatesAlongSecondTrajectory = FindPointAlongTimeSegment(secondTrajectoryFirstPoint, secondTrajectorySecondPoint, secondTrajectoryDistance);

				timeInterpolationCoefficient = glm::distance(secondTrajectoryFirstPoint, pointCoordinatesAlongSecondTrajectory) / glm::distance(secondTrajectoryFirstPoint, secondTrajectorySecondPoint);

				firstTrajectorydistance = glm::distance(firstTrajectoryFirstPoint, firstTrajectorySecondPoint) * timeInterpolationCoefficient;
				pointCoordinatesAlongFirstTrajectory = FindPointAlongTimeSegment(firstTrajectoryFirstPoint, firstTrajectorySecondPoint, firstTrajectorydistance);

				nearestPointAlongCoordinateSegment = FindPointAlongCoordinateSegment(pointCoordinates2D, pointCoordinatesAlongFirstTrajectory, pointCoordinatesAlongSecondTrajectory);
				newDistanceToPoint = glm::distance(nearestPointAlongCoordinateSegment, pointCoordinates2D);

				if (newDistanceToPoint >= distanceToPoint)
				{
					//Случай для какой-то всратой пограничной точки, которая ошибочно была определена, как интерполяционная (маловероятно, но такое может быть)
					parameters.isInterpolation = false;
					break;
				}
			}
		}
		
		//Если дистанция уменьшилась, то идем дальше
		else
		{
			while (newDistanceToPoint > 0.001)
			{
				distanceToPoint = newDistanceToPoint;
				secondTrajectoryDistance = secondTrajectoryDistance + glm::distance(pointCoordinates2D, nearestPointAlongCoordinateSegment);
				pointCoordinatesAlongSecondTrajectory = FindPointAlongTimeSegment(secondTrajectoryFirstPoint, secondTrajectorySecondPoint, secondTrajectoryDistance);

				timeInterpolationCoefficient = glm::distance(secondTrajectoryFirstPoint, pointCoordinatesAlongSecondTrajectory) / glm::distance(secondTrajectoryFirstPoint, secondTrajectorySecondPoint);

				firstTrajectorydistance = glm::distance(firstTrajectoryFirstPoint, firstTrajectorySecondPoint) * timeInterpolationCoefficient;
				pointCoordinatesAlongFirstTrajectory = FindPointAlongTimeSegment(firstTrajectoryFirstPoint, firstTrajectorySecondPoint, firstTrajectorydistance);

				nearestPointAlongCoordinateSegment = FindPointAlongCoordinateSegment(pointCoordinates2D, pointCoordinatesAlongFirstTrajectory, pointCoordinatesAlongSecondTrajectory);
				newDistanceToPoint = glm::distance(nearestPointAlongCoordinateSegment, pointCoordinates2D);

				if (newDistanceToPoint >= distanceToPoint)
				{
					parameters.isInterpolation = false;
					break;
				}
			}
		}
		bulletArrivalTime = externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.first].timeOfFlight + timeInterpolationCoefficient * (externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.second].timeOfFlight - externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.first].timeOfFlight);
	}

	// Если почти сразу попали в точку
	else
	{
		bulletArrivalTime = externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.first].timeOfFlight + timeInterpolationCoefficient * (externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.second].timeOfFlight - externalBallisticsData.externalBallisticsMap.find(interpolationData.angles.first)->second[interpolationData.indices.first].timeOfFlight);
	}
	

	//Еще раз проверяем, можно ли интерполировать
	if (!interpolationData.isInterpolation)
	{
		return std::nullopt;
	}

	return bulletArrivalTime;
}

std::map<double, std::vector<InterpolatedTrajectoryParameters>> ExternalBallistics::FindInterpolatedTrajectoryParams(std::map<double, std::vector<ExternalBallisticsParameters>>& externalBallisticsMap)
{
	InterpolatedTrajectoryParameters trajectoryParameters;
	std::vector<InterpolatedTrajectoryParameters> interpolatedTrajectoryVector;
	std::map<double, std::vector<InterpolatedTrajectoryParameters>> interpolatedTrajectoryMap;
	//Угол бросания
	double throwAngle;

	//Записали исходные данные
	trajectoryParameters.x = externalBallisticsMap.find(firstTrajectoryAngle)->second[0].x;
	trajectoryParameters.y = externalBallisticsMap.find(firstTrajectoryAngle)->second[0].y;
	trajectoryParameters.z = externalBallisticsMap.find(firstTrajectoryAngle)->second[0].z;
	trajectoryParameters.timeOfFlight = externalBallisticsMap.find(firstTrajectoryAngle)->second[0].timeOfFlight;
	trajectoryParameters.deviationAngle = 0;
	trajectoryParameters.bulletSpeed = externalBallisticsMap.find(firstTrajectoryAngle)->second[0].bulletSpeed;
	
	glm::dvec3 nextPointCoordinates;
	glm::dvec3 firstTrajectoryNextPointCoordinates;
	glm::dvec3 secondTrajectoryNextPointCoordinates;
	size_t index;

	//Начинаем цикл с вектора вторых значений, чтобы вычислить угол наклона траектории
	for (index = 1; index <= externalBallisticsMap.find(firstTrajectoryAngle)->second.size() && index <= externalBallisticsMap.find(secondTrajectoryAngle)->second.size(); ++index)
	{
		// Записываем отдельно последние координаты, т.к. нельзя посчитать угол наклона (отсутствует следующая точка)
		if (index == externalBallisticsMap.find(firstTrajectoryAngle)->second.size() || index == externalBallisticsMap.find(secondTrajectoryAngle)->second.size())
		{
			trajectoryParameters.trajectoryInclinationAngle = interpolatedTrajectoryVector.rbegin()->trajectoryInclinationAngle;
			trajectoryParameters.deviationAngle = interpolatedTrajectoryVector.rbegin()->deviationAngle;

			firstTrajectoryNextPointCoordinates =  { externalBallisticsMap.find(firstTrajectoryAngle)->second[index - 1].x,  externalBallisticsMap.find(firstTrajectoryAngle)->second[index - 1].y,  externalBallisticsMap.find(firstTrajectoryAngle)->second[index - 1].z };
			secondTrajectoryNextPointCoordinates = { externalBallisticsMap.find(secondTrajectoryAngle)->second[index - 1].x, externalBallisticsMap.find(secondTrajectoryAngle)->second[index - 1].y, externalBallisticsMap.find(secondTrajectoryAngle)->second[index - 1].z };

			nextPointCoordinates = firstTrajectoryNextPointCoordinates + (secondTrajectoryNextPointCoordinates - firstTrajectoryNextPointCoordinates) * coordinateInterpolationCoefficient;

			trajectoryParameters.x = nextPointCoordinates.x;
			trajectoryParameters.y = nextPointCoordinates.y;
			trajectoryParameters.z = nextPointCoordinates.z;
			trajectoryParameters.timeOfFlight = externalBallisticsMap.find(firstTrajectoryAngle)->second[index - 1].timeOfFlight;
			trajectoryParameters.bulletSpeed = externalBallisticsMap.find(firstTrajectoryAngle)->second[index - 1].bulletSpeed -
				(externalBallisticsMap.find(firstTrajectoryAngle)->second[index - 1].bulletSpeed - externalBallisticsMap.find(secondTrajectoryAngle)->second[index - 1].bulletSpeed) * coordinateInterpolationCoefficient;

			interpolatedTrajectoryVector.push_back(trajectoryParameters);

			break;
		}

		firstTrajectoryNextPointCoordinates  = { externalBallisticsMap.find(firstTrajectoryAngle)->second[index].x,  externalBallisticsMap.find(firstTrajectoryAngle)->second[index].y,  externalBallisticsMap.find(firstTrajectoryAngle)->second[index].z };
		secondTrajectoryNextPointCoordinates = { externalBallisticsMap.find(secondTrajectoryAngle)->second[index].x, externalBallisticsMap.find(secondTrajectoryAngle)->second[index].y, externalBallisticsMap.find(secondTrajectoryAngle)->second[index].z };
		
		nextPointCoordinates = firstTrajectoryNextPointCoordinates + (secondTrajectoryNextPointCoordinates - firstTrajectoryNextPointCoordinates) * coordinateInterpolationCoefficient;
		trajectoryParameters.trajectoryInclinationAngle = atan((nextPointCoordinates.y - trajectoryParameters.y) / (nextPointCoordinates.x - trajectoryParameters.x)) * 180/std::numbers::pi;
		trajectoryParameters.deviationAngle = atan((nextPointCoordinates.z - trajectoryParameters.z) / (nextPointCoordinates.x - trajectoryParameters.x)) * 180 / std::numbers::pi;

		if (index == 1)
		{
			throwAngle = trajectoryParameters.trajectoryInclinationAngle;
		}

		interpolatedTrajectoryVector.push_back(trajectoryParameters);

		trajectoryParameters.x = nextPointCoordinates.x;
		trajectoryParameters.y = nextPointCoordinates.y;
		trajectoryParameters.z = nextPointCoordinates.z;
		trajectoryParameters.timeOfFlight = externalBallisticsMap.find(firstTrajectoryAngle)->second[index].timeOfFlight;
		//Хз, насколько это адекватно и нужно, но пусть будет пока так
		trajectoryParameters.bulletSpeed = externalBallisticsMap.find(firstTrajectoryAngle)->second[index].bulletSpeed - 
			                              (externalBallisticsMap.find(firstTrajectoryAngle)->second[index].bulletSpeed - externalBallisticsMap.find(secondTrajectoryAngle)->second[index].bulletSpeed) * coordinateInterpolationCoefficient;
	}

	interpolatedTrajectoryMap.insert(std::make_pair(throwAngle, interpolatedTrajectoryVector));

	return interpolatedTrajectoryMap;
}

double ExternalBallistics::GetBulletFlightTime()
{
	return bulletArrivalTime;
}