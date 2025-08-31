#include "RWS.h"
#include "gtest/gtest.h"
#include <gmock/gmock.h>  
#include "SplittingIntoIntervals.h"
#include "FCS.h"
#include "ShootingModel.h"

// FindAimingPoint //
class TestFindAimingPoint
{
public:

	// Функция для определения, является ли распределение равномерным
	// В случае с распределением точек в окружности считается, что точки распределены равномерно, если количество радиусов от центра почти линейно увеличивается с увеличением длины радиуса
	// Проверено на листочке и в Excel по картинкам и числам
	bool IsDistributionUniform(double MOA)

	{
		std::vector<double> radiusAimingPoint;
		std::vector<double> numberOfValuesInRangeR;
		double linearityCoefficient;

		bool isDistribution;

		RWS uniformDistribution;

		for (int iterator = 0; iterator < 10000;  iterator++)
		{
			uniformDistribution.FindAimingPoint(iterator, MOA);
			if (MOA != 0)
			{
				radiusAimingPoint.push_back(sqrt(pow(uniformDistribution.xAimingPoint, 2) + pow(uniformDistribution.yAimingPoint, 2)));
			}

			else
			{
				return isDistribution = false;
			}
		}

		std::vector<double> intervals = valuesInInterval.DivideInterval(*std::min_element(radiusAimingPoint.begin(), radiusAimingPoint.end()), *std::max_element(radiusAimingPoint.begin(), radiusAimingPoint.end()), 10);
		
		for (int range = 0; range < 10; range++)
		{
			std::vector<std::pair<double, double>> ranges = {{intervals[range], intervals[range + 1]}};
			numberOfValuesInRangeR.push_back(valuesInInterval.CountInRanges(radiusAimingPoint, ranges));
		}

		linearityCoefficient = numberOfValuesInRangeR[9] / ((intervals[9] + intervals[10]) / 2);

		// Берем со второго значения, так как первое не совсем корректно из-за приближенности взятых интервалов
		for (int iterator = 1; iterator < 9; iterator++)
		{
			double currentLinearityCoefficient = numberOfValuesInRangeR[iterator] / ((intervals[iterator] + intervals[iterator + 1]) / 2);

			if  (numberOfValuesInRangeR[iterator+1] > numberOfValuesInRangeR[iterator]) 
			{
				if (linearityCoefficient >= currentLinearityCoefficient)
				{
					if (linearityCoefficient / currentLinearityCoefficient < 1.2)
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
					if (currentLinearityCoefficient / linearityCoefficient < 1.2)
					{
						isDistribution = true;
					}

					else
					{
						return isDistribution = false;
					}
				}
			}

			else 
			{
				return isDistribution = false;
			}
		}

		return isDistribution;
	}

	// Функция для определения того, попадают ли рандомные координаты в границы возможных диапазонов
	// В данном случае точки не должны выходить за круг, заданный МОА
	bool IsAimingPointRangesCorrect(double distanceOfTarget, double MOA)
	{
		bool correctRange;
		RWS aimingPontCoordinates;

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			
			glm::dvec2 coordinates = aimingPontCoordinates.FindAimingPoint(distanceOfTarget, MOA);

			if (sqrt(pow(coordinates.x, 2) + pow(coordinates.y, 2)) <= (aimingPontCoordinates.spreadAt100Meters / 2 / 100 * distanceOfTarget))
			{
				correctRange = true;
			}

			else
			{
				return correctRange = false;
			}
		}

		return correctRange;
	}

private:

	Values​​InInterval valuesInInterval;

};

// FindVerticalOffsetFromDistance //
class TestFindVerticalOffsetFromDistance
{
public:
	
	// Функция для определения, является ли распределение равномерным
	// Считается, что распределение равномерное, если в 10 диапазонах значений приблизительно равное число значений
	bool IsDistributionUniform(double distanceOfTarget, double sightAccuracy, std::map <double, double> estimatedIncidenceAngle)
	{

		std::vector<double> distanceInaccuracy;
		std::vector<double> numberOfValuesInRange;

		bool isDistribution;

		RWS uniformDistribution;

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			uniformDistribution.FindVerticalOffsetFromDistance(distanceOfTarget, sightAccuracy, estimatedIncidenceAngle);
			
			distanceInaccuracy.push_back(uniformDistribution.distanceInaccuracy);

		}

		std::vector<double> intervals = valuesInInterval.DivideInterval(*std::min_element(distanceInaccuracy.begin(), distanceInaccuracy.end()), *std::max_element(distanceInaccuracy.begin(), distanceInaccuracy.end()), 10);

		for (int range = 0; range < 10; range++)
		{
			std::vector<std::pair<double, double>> ranges = { {intervals[range], intervals[range + 1]} };
			numberOfValuesInRange.push_back(valuesInInterval.CountInRanges(distanceInaccuracy, ranges));
		}


		for (int iterator = 0; iterator < 10; iterator++)
		{

			if ( ((numberOfValuesInRange[iterator]) >= 850) && ((numberOfValuesInRange[iterator] - numberOfValuesInRange[iterator]) <= 1150))
			{
				isDistribution = true;
			}

			else
			{
				return isDistribution = false;
			}
		}
		return isDistribution;
	}

	// Функция для определения, является ли распределение нормальным
	// Считается, то распределение нормальное, если существует вершина "колокола" с максимальным числом значений
	// По левую и правую сторону от вершины число значений убывает
	// В три диапазона значений (max - 1; max; max + 1) входит больше 60% значений (всего диапазонов 10)
	bool IsDistributionNormal(double distanceOfTarget, double sightAccuracy, std::map <double, double> estimatedIncidenceAngle)
	{
		std::vector<double> verticalOffsetFromDistance;
		std::vector<double> numberOfValuesInRange;

		bool isDistribution;

		RWS normalDistribution;

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			normalDistribution.FindVerticalOffsetFromDistance(distanceOfTarget, sightAccuracy, estimatedIncidenceAngle);

			verticalOffsetFromDistance.push_back(normalDistribution.verticalOffsetFromDistance);

		}

		std::vector<double> intervals = valuesInInterval.DivideInterval(*std::min_element(verticalOffsetFromDistance.begin(), verticalOffsetFromDistance.end()), *std::max_element(verticalOffsetFromDistance.begin(), verticalOffsetFromDistance.end()), 10);

		for (int range = 0; range < 10; range++)
		{
			std::vector<std::pair<double, double>> ranges = { {intervals[range], intervals[range + 1]} };
			numberOfValuesInRange.push_back(valuesInInterval.CountInRanges(verticalOffsetFromDistance, ranges));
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


	// Функция для определения, попадают ли значения в возможные диапазоны
	// Отклонение возможных значений не может быть больше 4 сигм
	// На отклонение в размере 3 сигм суммарно справа и слева приходится больше 99% значений
	bool IsVerticalOffsetRangesCorrect(double distanceOfTarget, double sightAccuracy, std::map <double, double> estimatedIncidenceAngle)
	{
		bool isVerticalOffsetInRange;
		int nubmerOfPoints3Sigma = 0;
		RWS verticalOffsetFromDistance;

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			if (abs(verticalOffsetFromDistance.FindVerticalOffsetFromDistance(distanceOfTarget, sightAccuracy, estimatedIncidenceAngle).y) <= (verticalOffsetFromDistance.sigmaY * 3))
			{
				nubmerOfPoints3Sigma += 1;
			}
		}

		if ((nubmerOfPoints3Sigma >= 9900) && abs(verticalOffsetFromDistance.FindVerticalOffsetFromDistance(distanceOfTarget, sightAccuracy, estimatedIncidenceAngle).y) <= (verticalOffsetFromDistance.sigmaY * 4))
		{
			isVerticalOffsetInRange = true;
		}

		else
		{
			return isVerticalOffsetInRange = false;
		}

		return isVerticalOffsetInRange;
	}

private:

	Values​​InInterval valuesInInterval;

};

class TestFindSightAccuracy
{
public:

	bool IsDistributionUniformAndRangesCorrect(double sightAccuracy)
	{
		std::vector<double> sightAccuracyVector;
		std::vector<double> numberOfValuesInRange;

		bool isDistributionAndRangeCorrect;

		RWS uniformDistribution;

		for (int iterator = 0; iterator < 10000; iterator++)
		{
			
			sightAccuracyVector.push_back(uniformDistribution.FindSightAccuracy(sightAccuracy));
			
			if ((sightAccuracyVector[iterator] > sightAccuracy / 2) || (sightAccuracyVector[iterator] < -sightAccuracy / 2))
			{
				return isDistributionAndRangeCorrect = false;
			}

		}

		std::vector<double> intervals = valuesInInterval.DivideInterval(*std::min_element(sightAccuracyVector.begin(), sightAccuracyVector.end()), *std::max_element(sightAccuracyVector.begin(), sightAccuracyVector.end()), 10);

		for (int range = 0; range < 10; range++)
		{
			std::vector<std::pair<double, double>> ranges = { {intervals[range], intervals[range + 1]} };
			numberOfValuesInRange.push_back(valuesInInterval.CountInRanges(sightAccuracyVector, ranges));
		}

		for (int iterator = 0; iterator < 10; iterator++)
		{

			if (((numberOfValuesInRange[iterator]) >= 850) && ((numberOfValuesInRange[iterator] - numberOfValuesInRange[iterator]) <= 1150))
			{
				isDistributionAndRangeCorrect = true;
			}

			else
			{
				return isDistributionAndRangeCorrect = false;
			}
		}

		return isDistributionAndRangeCorrect;
	}

private:

	Values​​InInterval valuesInInterval;

};

class TestRWS : public ::testing::Test {

protected:

	void testFindImaginaryTargetPosition_1()
	{
		ADSPWeaponSystem weaponSystem;

		glm::dvec3 realTargetPosition(250, 300, 400);
		
		weaponSystem.transform.position = glm::dvec3(-140, 20.0, 30);

		RWS rws;

		auto coord = rws.FindImaginaryTargetPosition(weaponSystem.transform.position, realTargetPosition, 2, 2);
	}

};


TEST(FindAimingPoint, UniformDistributionPositiveMOA)
{
	TestFindAimingPoint uniformDistribution;

	EXPECT_EQ(uniformDistribution.IsDistributionUniform(3), true);
	EXPECT_EQ(uniformDistribution.IsDistributionUniform(1), true);
	EXPECT_EQ(uniformDistribution.IsDistributionUniform(10), true);
	EXPECT_EQ(uniformDistribution.IsDistributionUniform(100), true);
	EXPECT_EQ(uniformDistribution.IsDistributionUniform(0), false);
}

TEST(FindAimingPoint, AimingPointCoordinates)
{
	TestFindAimingPoint aimingPointCoordinates;

	EXPECT_EQ(aimingPointCoordinates.IsAimingPointRangesCorrect(1000, 2), true);
	EXPECT_EQ(aimingPointCoordinates.IsAimingPointRangesCorrect(0, 0.5), true);
	EXPECT_EQ(aimingPointCoordinates.IsAimingPointRangesCorrect(1, 0), true);
	EXPECT_EQ(aimingPointCoordinates.IsAimingPointRangesCorrect(-100, 10), false);

}




TEST(VerticalOffsetFromDistance, UniformDistribution)
{
	std::map<double, double> estimatedIncidenceAngle;
	estimatedIncidenceAngle.insert(std::make_pair(0, 0.001));
	estimatedIncidenceAngle.insert(std::make_pair(100, 0.05));
	estimatedIncidenceAngle.insert(std::make_pair(200, 0.1166));
	estimatedIncidenceAngle.insert(std::make_pair(300, 0.1833));
	estimatedIncidenceAngle.insert(std::make_pair(400, 0.2833));
	estimatedIncidenceAngle.insert(std::make_pair(500, 0.4166));
	estimatedIncidenceAngle.insert(std::make_pair(600, 0.6));
	estimatedIncidenceAngle.insert(std::make_pair(700, 0.8333));
	estimatedIncidenceAngle.insert(std::make_pair(800, 1.1166));
	estimatedIncidenceAngle.insert(std::make_pair(900, 1.4666));
	estimatedIncidenceAngle.insert(std::make_pair(1000, 1.866));

	TestFindVerticalOffsetFromDistance uniformDistribution;

	EXPECT_EQ(uniformDistribution.IsDistributionUniform(1000, 1, estimatedIncidenceAngle), true);
	EXPECT_EQ(uniformDistribution.IsDistributionUniform(100, 10, estimatedIncidenceAngle), true);
	EXPECT_EQ(uniformDistribution.IsDistributionUniform(10000, 20, estimatedIncidenceAngle), true);
	EXPECT_EQ(uniformDistribution.IsDistributionUniform(0, 20, estimatedIncidenceAngle), true);
}

TEST(VerticalOffsetFromDistance, NormalDistribution)
{
	std::map<double, double> estimatedIncidenceAngle;
	estimatedIncidenceAngle.insert(std::make_pair(100, 0.036));
	estimatedIncidenceAngle.insert(std::make_pair(200, 0.084));
	estimatedIncidenceAngle.insert(std::make_pair(300, 0.15));
	estimatedIncidenceAngle.insert(std::make_pair(400, 0.234));
	estimatedIncidenceAngle.insert(std::make_pair(500, 0.366));
	estimatedIncidenceAngle.insert(std::make_pair(600, 0.534));
	estimatedIncidenceAngle.insert(std::make_pair(700, 0.786));
	estimatedIncidenceAngle.insert(std::make_pair(800, 1.152));
	estimatedIncidenceAngle.insert(std::make_pair(900, 1.566));
	estimatedIncidenceAngle.insert(std::make_pair(1000, 2.052));

	TestFindVerticalOffsetFromDistance normalDistribution;

	EXPECT_EQ(normalDistribution.IsDistributionNormal(500, 10, estimatedIncidenceAngle), true);
	EXPECT_EQ(normalDistribution.IsDistributionNormal(2, 1, estimatedIncidenceAngle), true);
	EXPECT_EQ(normalDistribution.IsDistributionNormal(1000, 5, estimatedIncidenceAngle), true);
	EXPECT_EQ(normalDistribution.IsDistributionNormal(0, 5, estimatedIncidenceAngle), true);
}

TEST(VerticalOffsetFromDistance, IsVerticalOffsetFromDistanceRangesCorrect)
{
	std::map<double, double> estimatedIncidenceAngle;
	estimatedIncidenceAngle.insert(std::make_pair(100, 0.05));
	estimatedIncidenceAngle.insert(std::make_pair(200, 0.1166));
	estimatedIncidenceAngle.insert(std::make_pair(300, 0.1833));
	estimatedIncidenceAngle.insert(std::make_pair(400, 0.2833));
	estimatedIncidenceAngle.insert(std::make_pair(500, 0.4166));
	estimatedIncidenceAngle.insert(std::make_pair(600, 0.6));
	estimatedIncidenceAngle.insert(std::make_pair(700, 0.8333));
	estimatedIncidenceAngle.insert(std::make_pair(800, 1.1166));
	estimatedIncidenceAngle.insert(std::make_pair(900, 1.4666));
	estimatedIncidenceAngle.insert(std::make_pair(1000, 1.866));

	TestFindVerticalOffsetFromDistance verticalOffsetFromDistance;

	EXPECT_EQ(verticalOffsetFromDistance.IsVerticalOffsetRangesCorrect(1000, 0.5, estimatedIncidenceAngle), true);
	EXPECT_EQ(verticalOffsetFromDistance.IsVerticalOffsetRangesCorrect(500, 10, estimatedIncidenceAngle), true);
	EXPECT_EQ(verticalOffsetFromDistance.IsVerticalOffsetRangesCorrect(0, 0, estimatedIncidenceAngle), true);
	EXPECT_EQ(verticalOffsetFromDistance.IsVerticalOffsetRangesCorrect(0, 15, estimatedIncidenceAngle), true);
}

TEST(SightAccuracy, isDistributionAndRangesCorrect)
{
	TestFindSightAccuracy sightAccuracy;

	EXPECT_EQ(sightAccuracy.IsDistributionUniformAndRangesCorrect(1), true);
	EXPECT_EQ(sightAccuracy.IsDistributionUniformAndRangesCorrect(0), true);
	EXPECT_EQ(sightAccuracy.IsDistributionUniformAndRangesCorrect(100), true);
}

TEST_F(TestRWS, testFindImaginaryTargetPosition)
{
	testFindImaginaryTargetPosition_1();
}