#include "Utilities.h"
#include "logger.h"
#include <Eigen/Dense>
#include "glm/glm.hpp"
#include <cmath>

double Utilities::Interpol(const std::vector<double>& independentVariable, const std::vector<double>& dependentVariable, double argument, int polynomialDegree)
{
	Logger::writeLog("Utilities::Interpol_dbl is running", spdlog::level::info);

	bool isArgumentInPoint;

	if (independentVariable.size() != dependentVariable.size())
	{
		throw std::logic_error ("Error. The dimension of the dependent and independent variables does not same");

		return 0.0;
	}

	// Проверяем, не равен ли входной аргумент числу, которому уже соответствует определенный параметр
	for (int iterator = 0; iterator < independentVariable.size(); iterator++)
	{
		if (argument == independentVariable[iterator])
		{
			isArgumentInPoint = true;
			return dependentVariable[iterator];
		}

		else
		{
			isArgumentInPoint = false;
		}
	}

	

	// Минимальное число аргументов для инетрполяции - 4 (для 4 степени)
	if ((independentVariable.size() < 4) && isArgumentInPoint == false)
	{
		throw std::logic_error("Not enough points for approximation");
		return 0.0;
	}

	// Минимальное число аргументов для адекватной экстраполяции 
	if (  ((argument < *std::min_element(independentVariable.begin(), independentVariable.end()) 
		|| argument  > *std::max_element(independentVariable.begin(), independentVariable.end())) && polynomialDegree == 3 && independentVariable.size() < 6) ||
		  ((argument < *std::min_element(independentVariable.begin(), independentVariable.end())
		|| argument  > *std::max_element(independentVariable.begin(), independentVariable.end())) && polynomialDegree == 4 && independentVariable.size() < 7))
	{
		throw std::logic_error("Not enough points for extrapolation");

		return 0.0;
	}

	// Перезадаем степень полинома, иначе расчеты будут выдавать сильную погрешность 
	if (polynomialDegree != 3 && independentVariable.size() < 5 && isArgumentInPoint == false)
	{
		polynomialDegree = 3;
	}

	//Сумма значений независимых переменных (x) в степени 1, 2, 3 ... 8, а также сумма значений зависимых переменных (y), умноженных на x
	double sumX1 = 0;
	double sumX2 = 0;
	double sumX3 = 0;
	double sumX4 = 0;
	double sumX5 = 0;
	double sumX6 = 0;
	double sumX7 = 0;
	double sumX8 = 0;

	double sumY   = 0;
	double sumX1Y = 0;
	double sumX2Y = 0;
	double sumX3Y = 0;
	double sumX4Y = 0;
	

	for (int iterator = 0; iterator < (independentVariable.size()); iterator++)
	{
		sumX1 += pow(independentVariable[iterator], 1);
		sumX2 += pow(independentVariable[iterator], 2);
		sumX3 += pow(independentVariable[iterator], 3);
		sumX4 += pow(independentVariable[iterator], 4);
		sumX5 += pow(independentVariable[iterator], 5);
		sumX6 += pow(independentVariable[iterator], 6);
		sumX7 += pow(independentVariable[iterator], 7);
		sumX8 += pow(independentVariable[iterator], 8);

		sumY   += dependentVariable[iterator];
		sumX1Y += (independentVariable[iterator] * dependentVariable[iterator]);
		sumX2Y += (pow(independentVariable[iterator], 2) * dependentVariable[iterator]);
		sumX3Y += (pow(independentVariable[iterator], 3) * dependentVariable[iterator]);
		sumX4Y += (pow(independentVariable[iterator], 4) * dependentVariable[iterator]);
	}

	switch (polynomialDegree)
	{
	case(3):
	{
		//Составление матрицы левых частей (матрица аргументов)
		glm::dmat4x4 argumentMatrix = glm::dmat4x4
		(independentVariable.size(), sumX1, sumX2, sumX3, 
			                  sumX1, sumX2, sumX3, sumX4, 
			                  sumX2, sumX3, sumX4, sumX5, 
			                  sumX3, sumX4, sumX5, sumX6);

		//Составление матрицы правых частей
		glm::dvec4 rightSideVector = glm::dvec4(sumY, sumX1Y, sumX2Y, sumX3Y);

		//Вычисление обратной матрицы
		glm::dmat4x4 inverseMatrix = glm::inverse(argumentMatrix);

		//Определение вектора коэффициентов для составления полинома 3 степени (y = vec0 + vec1 * x + vec2 * x^2 + vec3 * x^3)
		glm::dvec4 coefficientVector = inverseMatrix * rightSideVector;

		//Возвращение значения функции (y) для входного значения аргумента (x)
		return (coefficientVector[0] + coefficientVector[1] * argument + coefficientVector[2] * pow(argument, 2) + coefficientVector[3] * pow(argument, 3));
	}
	break;

	case(4):
	{
		//Составление матрицы левых частей (матрица аргументов)
		Eigen::Matrix<double, 5, 5> argumentMatrix;
		argumentMatrix << independentVariable.size(), sumX1, sumX2, sumX3, sumX4,
			                                   sumX1, sumX2, sumX3, sumX4, sumX5,
			                                   sumX2, sumX3, sumX4, sumX5, sumX6,
			                                   sumX3, sumX4, sumX5, sumX6, sumX7,
			                                   sumX4, sumX5, sumX6, sumX7, sumX8;

		//Составление матрицы правых частей
		Eigen::Vector<double, 5> rightSideVector;
		rightSideVector << sumY, sumX1Y, sumX2Y, sumX3Y, sumX4Y;

		//Вычисление обратной матрицы
		Eigen::Matrix<double, 5, 5> inverseMatrix = argumentMatrix.inverse();

		//Определение вектора коэффициентов для составления полинома 4 степени (y = vec0 + vec1 * x + vec2 * x^2 + vec3 * x^3 + vec4 * x^4)
		Eigen::VectorXd coefficientVector = inverseMatrix * rightSideVector;
	
		// Возвращение значения функции (y) для входного значения аргумента (x)
		return (coefficientVector[0] + coefficientVector[1] * argument + coefficientVector[2] * pow(argument, 2) + coefficientVector[3] * pow(argument, 3) + coefficientVector[4] * pow(argument, 4));
	}
	break;

	default:
	{
		// По умолчанию используется полином 4 степени
		Eigen::Matrix<double, 5, 5> argumentMatrix;
		argumentMatrix << independentVariable.size(), sumX1, sumX2, sumX3, sumX4,
			                                   sumX1, sumX2, sumX3, sumX4, sumX5,
			                                   sumX2, sumX3, sumX4, sumX5, sumX6,
			                                   sumX3, sumX4, sumX5, sumX6, sumX7,
			                                   sumX4, sumX5, sumX6, sumX7, sumX8;

		Eigen::Vector<double, 5> rightSideVector;
		rightSideVector << sumY, sumX1Y, sumX2Y, sumX3Y, sumX4Y;

		Eigen::Matrix<double, 5, 5> inverseMatrix = argumentMatrix.inverse();

		Eigen::VectorXd coefficientVector = inverseMatrix * rightSideVector;
		return (coefficientVector[0] + coefficientVector[1] * argument + coefficientVector[2] * pow(argument, 2) + coefficientVector[3] * pow(argument, 3) + coefficientVector[4] * pow(argument, 4));
	}
	break;
	}
}

double Utilities::Interpol(const std::map<double, double>& independentAndDependentVariables, double argument, PolynomialDegree polynomialDegree)
{
	
	Logger::writeLog("Utilities::Interpol_map is running", spdlog::level::info);

	bool isArgumentInPoint;

	// Проверяем, не равен ли входной аргумент числу, которому уже соответствует определенный параметр
	for (auto iterator = independentAndDependentVariables.begin(); iterator != independentAndDependentVariables.end(); iterator++)
	{
		if (argument == iterator->first)
		{
			isArgumentInPoint = true;
			return (iterator->second);
		}

		else
		{
			isArgumentInPoint = false;
		}
	}

	// Минимальное число аргументов для инетрполяции - 4 (для 4 степени)
	if ((independentAndDependentVariables.size() < 4) && isArgumentInPoint == false)
	{
		throw std::logic_error("Not enough points for approximation");
		return 0.0;
	}
	
	// Минимальное число аргументов для адекватной экстраполяции 
	if  (((argument < independentAndDependentVariables.begin()->first
		|| argument > (--independentAndDependentVariables.end())->first) && polynomialDegree == 3 && independentAndDependentVariables.size() < 6) ||
		 ((argument < independentAndDependentVariables.begin()->first
		|| argument > (--independentAndDependentVariables.end())->first) && polynomialDegree == 4 && independentAndDependentVariables.size() < 7))
	{
		throw std::logic_error("Not enough points for extrapolation");
		return 0.0;
	}
	
	// Перезадаем степень полинома, иначе расчеты будут выдавать сильную погрешность 
	if (polynomialDegree != 3 && independentAndDependentVariables.size() < 5 && isArgumentInPoint == false)
	{
		polynomialDegree = three;
	}

	//Сумма значений независимых переменных (x) в степени 1, 2, 3 ... 8, а также сумма значений зависимых переменных (y), умноженных на x
	double sumX1 = 0;
	double sumX2 = 0;
	double sumX3 = 0;
	double sumX4 = 0;
	double sumX5 = 0;
	double sumX6 = 0;
	double sumX7 = 0;
	double sumX8 = 0;

	double sumY   = 0;
	double sumX1Y = 0;
	double sumX2Y = 0;
	double sumX3Y = 0;
	double sumX4Y = 0;

	double independentVariable;
	double dependentVariable;

	for (auto iterator = independentAndDependentVariables.begin(); iterator != independentAndDependentVariables.end(); iterator++)
	{
		independentVariable = iterator->first;
		dependentVariable   = iterator->second;

		sumX1 += pow(independentVariable, 1);
		sumX2 += pow(independentVariable, 2);
		sumX3 += pow(independentVariable, 3);
		sumX4 += pow(independentVariable, 4);
		sumX5 += pow(independentVariable, 5);
		sumX6 += pow(independentVariable, 6);
		sumX7 += pow(independentVariable, 7);
		sumX8 += pow(independentVariable, 8);

		sumY   += dependentVariable;
		sumX1Y += (independentVariable * dependentVariable);
		sumX2Y += (pow(independentVariable, 2) * dependentVariable);
		sumX3Y += (pow(independentVariable, 3) * dependentVariable);
		sumX4Y += (pow(independentVariable, 4) * dependentVariable);
	}

	switch (polynomialDegree)
	{
	case(3):
	{
		//Составление матрицы левых частей (матрица аргументов)
		Eigen::Matrix<double, 4, 4> argumentMatrix;
		argumentMatrix << independentAndDependentVariables.size(), sumX1, sumX2, sumX3,
			                                                sumX1, sumX2, sumX3, sumX4, 
			                                                sumX2, sumX3, sumX4, sumX5, 
			                                                sumX3, sumX4, sumX5, sumX6;

		//Составление матрицы правых частей
		Eigen::Vector<double, 4> rightSideVector;
		rightSideVector << sumY, sumX1Y, sumX2Y, sumX3Y;

		//Вычисление обратной матрицы
		Eigen::Matrix<double, 4, 4> inverseMatrix = argumentMatrix.inverse();

		//Определение вектора коэффициентов для составления полинома 4 степени (y = vec0 + vec1 * x + vec2 * x^2 + vec3 * x^3)
		Eigen::VectorXd coefficientVector = inverseMatrix * rightSideVector;

		//Возвращение значения функции (y) для входного значения аргумента (x)
		return (coefficientVector[0] + coefficientVector[1] * argument + coefficientVector[2] * pow(argument, 2) + coefficientVector[3] * pow(argument, 3));
	}
	break;

	case(4):
	{
		//Составление матрицы левых частей (матрица аргументов)
		Eigen::Matrix<double, 5, 5> argumentMatrix;
		argumentMatrix << independentAndDependentVariables.size(), sumX1, sumX2, sumX3, sumX4,
			                                                sumX1, sumX2, sumX3, sumX4, sumX5,
			                                                sumX2, sumX3, sumX4, sumX5, sumX6,
			                                                sumX3, sumX4, sumX5, sumX6, sumX7,
			                                                sumX4, sumX5, sumX6, sumX7, sumX8;

		//Составление матрицы правых частей
		Eigen::Vector<double, 5> rightSideVector;
		rightSideVector << sumY, sumX1Y, sumX2Y, sumX3Y, sumX4Y;

		//Вычисление обратной матрицы
		Eigen::Matrix<double, 5, 5> inverseMatrix = argumentMatrix.inverse();

		//Определение вектора коэффициентов для составления полинома 4 степени (y = vec0 + vec1 * x + vec2 * x^2 + vec3 * x^3 + vec4 * x^4)
		Eigen::VectorXd coefficientVector = inverseMatrix * rightSideVector;

		// Возвращение значения функции (y) для входного значения аргумента (x)
		return (coefficientVector[0] + coefficientVector[1] * argument + coefficientVector[2] * pow(argument, 2) + coefficientVector[3] * pow(argument, 3) + coefficientVector[4] * pow(argument, 4));
	}
	break;

	}
}

UAV::FileType Utilities::GetFileType(std::string filename)
{
	size_t pointIndex = filename.find_last_of('.');
	std::string fileType = filename.substr(pointIndex);
	if (fileType == ".stl") {
		return UAV::FileType::STL;
	}
	else if (fileType == ".gltf") {
		return UAV::FileType::GLTF;
	}
	else {
		return UAV::FileType::STL;
	}
}
