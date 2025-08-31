#pragma once

#include "UAV.h"

#include "glm/glm.hpp"

#include <map>

class UAV;

class Utilities
{
public:

	///Пока реализована возможность считать только для 3 или 4 степени плинома
	enum PolynomialDegree { three = 3, four = 4 };

	/*!\details
	 * Метод для аппроксимации данных (вычисление приближенной функции) по известным значениям независимых переменных (x) и зависимых переменных (y)
	 * Метод возвращает значение функции для заданного аргумента согласно методу наименьших квадратов (МНК)
	 * В качестве модели для аппроксимации используется полином 3 (max погрешность - 4 %) или 4 (max погрешность - 0,1 %) степени.
	 * Вызов функции через Utilities::interpol()
	 * 4 аргумент отвечает за выбор полинома, 3 и 4 степени соответственно
	 * \param independentVariable Независимые переменные
	 * \param dependentVariable Зависимые переменные
	 * \param argument Независимая переменная от которой нахожим переменную, например: у нас есть параметры рассеивания на 100 и 300 метров, 
	 * а нам надо найти на 200 метров, аргументом в данном случае является 200 метров
	 * \param polynomialDegree Степень полинома 3 или 4, более точной является 4 степень
	 * \return Значение зависимой переменной заданного аргумента
	*/
	double static Interpol(const std::vector<double>& independentVariable, const std::vector<double>& dependentVariable, double argument, int polynomialDegree);

	// Микро рефакторинг аппроксимации с сохранением функционала
	double static Interpol(const std::map<double, double>& independentAndDependentVariables, double argument, PolynomialDegree polynomialDegree);

	static UAV::FileType GetFileType(std::string filename);

	// Метод для теста
	friend class TestApproximation;

private:

	
	
};


