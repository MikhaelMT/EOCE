#pragma once
#include <vector>

class Values​​InInterval
{
public:

	// Функция для разделения множества значений по интервалам
	std::vector<double> static DivideInterval(double startValue, double endValue, int numberOfIntervals);

	// Функция для подсчета числа значений, попадающих в интервал
	int static CountInRanges(const std::vector<double>& vector, const std::vector<std::pair<double, double>>& ranges);

private:

};

