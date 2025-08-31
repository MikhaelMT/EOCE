#include "SplittingIntoIntervals.h"

// Функция для разделения множества значений по интервалам
std::vector<double> Values​​InInterval::DivideInterval(double startValue, double endValue, int numberOfIntervals)
{
	std::vector<double> intervals;

	double step = (endValue - startValue) / numberOfIntervals;

	for (int iterator = 0; iterator <= numberOfIntervals; ++iterator)
	{
		intervals.push_back(startValue + iterator * step); // Добавляем границы интервалов
	}

	return intervals;
}

// Функция для подсчета числа значений, попадающих в интервал
int Values​​InInterval::CountInRanges(const std::vector<double>& vector, const std::vector<std::pair<double, double>>& ranges)
{
	{
		int count = 0;

		for (int iterator = 0; iterator < (vector.size() - 1); iterator++)
		{
			double value = vector[iterator];
			if ((ranges[0].first <= value) && (value <= ranges[0].second))
			{
				count += 1;
			}
		}

		return count;

	};
}