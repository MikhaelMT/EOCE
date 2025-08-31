#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <map>
#include <nanoflann.hpp>
#include <numbers>
#include <optional>

// Структура облака с центрами четырехугольников для построения K-D дерева
struct QuadranglesCenterCloud
{
	std::vector<std::pair<double, double>> coordinates;
	std::vector<std::pair<double, double>> throwAngles;
	std::vector<std::pair<double, double>> indices;

	// Метод для определения числа вычисленных центров (для nanoflann) 
	inline size_t kdtree_get_point_count() const { return coordinates.size(); }

	// Метод для nanoflann
	inline size_t kdtree_get_pt(const size_t index, const size_t dim /* ? */) const
	{
		if (dim == 0) return coordinates[index].first;
		else return coordinates[index].second;
	}

	// Метод для nanoflann (в нашем случае не используется)
	template <class BBOX>
	bool kdtree_get_bbox(BBOX&) const { return false; }
};

// Структура, описывающая параметры внешней баллистики пули
struct ExternalBallisticsParameters
{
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
};

//Структура данных для интерполированной промежуточной траектории
struct InterpolatedTrajectoryParameters
{
	//Координата X пули
	double x;
	//Координата Y пули
	double y;
	//Координата Z пули
	double z;
	//Время полета пули
	double timeOfFlight;
	//Скорость пули
	double bulletSpeed;
	//Угол наклона траектории, первое значение - угол бросания
	double trajectoryInclinationAngle;
	//Угол пути (угол бокового отклонения)
	double deviationAngle;
};

struct ExternalBallisticsData
{
	struct QuadranglesCenterCloud quadranglesCenterCloud;
	std::map<double, std::vector<ExternalBallisticsParameters>> externalBallisticsMap;
	std::map<double, std::vector<InterpolatedTrajectoryParameters>> idealInterpolatedBallistics;
};


class ExternalBallistics
{

public:

	double GetNearestThrowAngle();

	//Создание псевдонима K-D дерева
	using KDTree = nanoflann::KDTreeSingleIndexAdaptor<nanoflann::L2_Simple_Adaptor<double, QuadranglesCenterCloud>, QuadranglesCenterCloud, 2 /* размерность пространства*/>;
	void Build2DTree(const QuadranglesCenterCloud& quadranglesCenterCloud, int leavesNumber, int spaceDimention);

	//Поиск времени полета пули к указанной точке в плоскости XY
	std::optional<double> FindFlightTimeToPoint(ExternalBallisticsData& externalBallisticsData, glm::dvec2& pointCoordinates);
	//Данные интерполированной траектории
	std::map<double, std::vector<InterpolatedTrajectoryParameters>> FindInterpolatedTrajectoryParams(std::map<double, std::vector<ExternalBallisticsParameters>>& externalBallisticsMap);
	double GetBulletFlightTime();

	friend class TestExternalBallistics;

private:

	std::shared_ptr<KDTree> kdtree;

	//Время прилета пули в заданную точку
	double bulletArrivalTime;
	//Коэффициент интерполяции, по которому строится промежуточная траектория
	double coordinateInterpolationCoefficient;
	//Точка на баллистической траектории с меньшим углом бросания 
	glm::dvec2 pointCoordinatesAlongFirstTrajectory;
	//Точка на баллистической траектории с большим углом бросания     Отрезок для интерполяции промежуточной между двумя траекториями точки
	glm::dvec2 pointCoordinatesAlongSecondTrajectory;
	//Два угла бросания, по которым строится промежуточная траектория
	double firstTrajectoryAngle;
	double secondTrajectoryAngle;

	//Структура ближайших центров четырехугольников
	struct CentersParameters
	{
		double firstAngle;
		double secondAngle;
		double x;
		double y;
		size_t firstIndex;
		size_t secondIndex;
	};

	//Структура данных для интерполяции
	struct InterpolationData
	{
		bool isInterpolation;
		std::pair<double, double> indices;
		std::pair<double, double> angles;
	};

	InterpolationData parameters;

	//Поиск ближайших центров четырехугольников
	std::multimap<double, CentersParameters> FindNearestCenters(ExternalBallisticsData& externalBallisticsData, glm::dvec2 pointCoordinates2D, size_t numberOfResults);

	//Поиск координат для интерполяции времени и траектории для искомой точки
	InterpolationData FindTrajectoriesInterpolationData(std::multimap<double, ExternalBallistics::CentersParameters>& centersParameters, ExternalBallisticsData& externalBallisticsData, glm::dvec2& pointCoordinates2D);

	//Фукнция для вычисления векторного произведения (для определения ориентации точки относительно четырехугольника)
	double CrossProduct(const glm::dvec2& fisrtPoint, const glm::dvec2& secondPoint);
	//Функция для проверки, лежит ли точка в треугольнике
	bool IsPointInTriangle(glm::dvec2& pointCoordinates, glm::dvec2& firstTrajectoryPoint, glm::dvec2& secondTrajectoryPoint, glm::dvec2& thirdTrajectoryPoint);
	//Функция для определения, лежит ли точка в четырехугольнике
	bool IsPointInQuadrilateral(glm::dvec2& pointCoordinates, glm::dvec2& firstTrajectoryPoint, glm::dvec2& secondTrajectoryPoint, glm::dvec2& thirdTrajectoryPoint, glm::dvec2& fourthTrajectoryPoint);

	//Функция для перебора соседних четырехугольников
	void EnumerationOfQuadrangles(size_t newFirstIndex, std::pair<double, double> newAngles, glm::dvec2& pointCoordinates, std::map<double, std::vector<ExternalBallisticsParameters>>& externalBallisticsMap);

	//Функция для нахождения координат точки, отложенной вдоль отрезка от его начала
	glm::dvec2 FindPointAlongTimeSegment(glm::dvec2 firstPointCoordinates, glm::dvec2 secondPointCoordinates, double distance);
	//Функция для нахождения расстояния от точки до отрезка, соединяющего
	glm::dvec2 FindPointAlongCoordinateSegment(glm::dvec2& pointCoordinates, glm::dvec2 pointCoordinatesAlongFirstTrajectory, glm::dvec2 pointCoordinatesAlongSecondTrajectory);

};
