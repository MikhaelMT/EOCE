#pragma once

#include <string>
#include <vector>

#include "CSVWriter.h"

///Класс вывода данных в CSV файл 
class OutputData
{
public:
	OutputData() = default;
	
	int burstNumber;//Номер очереди стрельбы
	double slantFiringRange;//Наклонная дальность стрельбы
	double hitsFrequency;//Вероятность попадания
	double summaryFrequency;//Суммарная вероятность
	std::vector<double> hitsFrequencyVector;
	double x, y, z;//Координаты БПЛА
	double xLead, yLead, zLead;
	double flightTime;//Время полета БПЛА
	/// Функция для записи наименования столбцов
	void writeColumnLabels(std::string filename) const;
	/// Функция для записи данных в таблицу
	void writeData(std::string filename) const;
	double CalculateSummaryFrequency();
protected:

private:
	std::string filename;
	std::string burstNumberLabel;
	bool labels;
};
