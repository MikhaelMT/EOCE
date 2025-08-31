#pragma once

#include "UAV.h"
#include "ADSystem.h"
#include "Ammo.h"
#include "Utilities.h"
#include "Geometry.h"

#include <utility>

//!\brief Класс стрелкового модуля
class ShootingModel {

public:
	/*!\brief Не используется
	* \warning Старая функция, не используется
	*/
	void StartCalculations(ADSPWeaponSystem weaponSystem, UAV uav, size_t burstLength, int aimingPoint, size_t simulationCount);

	/*!\brief Модель оценки эффективности на картинной плоскости
	* 
	* Функция обеспечивает расчет ведения стрельбы по БПЛА
	* 
	* \image html 2dPlane.png
	* 
	* \param weaponSystem Комплекс поражения БПЛА
	* \param uav Беспилотный летательный аппарат
	* \param burstLength Длина очереди
	* \param aimingPoint Точка прицеливания (Для стрельбы без сопровождения)
	* \param simulationCount Количество итераций (Чем больше, тем точнее, но 1000 оптимальный вариант скорость выполнения-точность)
	* \param barrelCount Количество стволов у вооружения
	* 
	* \warning Модель учитывает только одно попадание по цели
	* \warning Модель не учитывает угол падения пули
	*/
	void StartCalculationsMultipleBarrels (ADSPWeaponSystem weaponSystem, UAV uav, size_t burstLength, int aimingPoint, size_t simulationCount, size_t barrelCount);

	void StartCalculationsMultipleBarrels3D(ADSPWeaponSystem& weaponSystem, ExternalBallistics& externalBallistics, UAV& uav, size_t burstLength, int aimingPoint, size_t simulationCount, size_t barrelCount);

	//Рандом траекторных параметров с учетом рассеивания
	std::map<double, std::vector<InterpolatedTrajectoryParameters>> RandomShotsDispersion(ExternalBallisticsData& externalBallisticsData, ExternalBallistics& externalBallistics, const std::map<double, MeasuresOfDispersion>& measuresOfDispersionMap);

	/*!\brief Координаты точки прилета пуль / снарядов на картинной плоскости
	* 
	* \param aimingPoint координаты точки прицеливания
	* \param distanceErrorPoint координаты точки ошибки дальности
	* \param distanceOfTarget наклонная дальность до цели
	* \param measuresOfDispersionMap параметры рассеивания
	* 
	* \return Координату точки на картинной плоскости
	*/
	glm::dvec2 FindHitPoint(glm::dvec2 aimingPoint, glm::dvec2 distanceErrorPoint, double distanceOfTarget, const std::map<double, MeasuresOfDispersion>& measuresOfDispersionMap);

	/*!\brief Координаты точки прилета пуль / снарядов на картинной плоскости для 3D
	* 
	* \param aimingPoint координаты точки прицеливания
	* \param measuresOfDispersionMap параметры рассеивания
	* 
	* \return Рассеивание Св, Сб на 100 метров
	*/
	std::map <double, std::pair<double, double>> FindHitPoint100M3D(const std::map<double, MeasuresOfDispersion>& measuresOfDispersionMap);

	/*!\brief Метод для регистрации попаданий в контур БПЛА
	* 
	* \warning Используется в старом методе StartCalculations
	*/
	bool IsHitRegistration2D(std::vector<ObjectGeometry::Triangle>& uavProjection, glm::dvec2& hitPoint);

	/*!\brief Метод для регистрации попаданий в контур БПЛА
	*
	* \param uavProjection вектор треугольников с проекцией БПЛА
	* \param hitPoint вектор точек "выстрела" на картинной плоскости
	*/
	bool IsHitRegistration2D(std::vector<ObjectGeometry::Triangle>& uavProjection, std::vector<glm::dvec2>& hitPoint);
	bool IsHitRegistration3D(std::vector<std::vector<InterpolatedTrajectoryParameters>> externalBallisticsData, std::vector<UAV> uavVector);
	bool LineSegmentTriangleIntersection3D(glm::dvec3& firstPointLine, glm::dvec3& secondPointLine, ObjectGeometry::Triangle& triangle);

	/*!\brief Метод для определения необходимого количества попаданий для уничтожения БПЛА
	* Количество попаданий взято в два раза больше, поскольку пуля может пролететь сквозь некоторые модули и повредить другие
	*/
	std::pair<ObjectGeometry::Attributes::Module, size_t> NumberOfHitsForDefeat(ObjectGeometry::Attributes::Module module);
	
	/*!\brief Метод для нахождения треугольников с попаданиями
	* Метод включает все треугольники пересекаемые с траекторией пули
	*/
	std::vector<ObjectGeometry::Triangle> FindHitTriangles(std::vector<std::vector<InterpolatedTrajectoryParameters>> externalBallisticsData, std::vector<UAV> uavVector);
	
	bool IsSegmentInAABBOrIntersect(const glm::dvec3& lineStart, const glm::dvec3& lineEnd, AABB aabb);

	/*!\brief Метод для определения уничтожения БПЛА
	*/
	bool IsDestroyed(std::vector<ObjectGeometry::Triangle> hitTrianglesVec);
	
	bool GetIntersectionPoint(const glm::dvec3& lineStart, const glm::dvec3& lineEnd,
		const glm::dvec3& planePoint, const glm::dvec3& planeNormal,glm::dvec3& outIntersectionPoint);

	//!Сеттер времени начала очереди (то же самое что и работное время)
	void SetStartBurstTime(double startTime);

	//!Геттер значения частоты попаданий
	double GetResult();
	double GetResult3D();
	double GetFlightTime();
	double GetTurretTime();
	glm::dvec3 GetLeadPoint();
	std::optional<glm::dvec3>  GetLeadPoint3D();
	/*!\brief Геттер для получения времени конца очереди
	* 
	*  \f[ endTime = burstStartTime + burstLength * timeBetweenShots \f].
	*/
	double GetEndBurstTime(ADSPWeaponSystem weaponSystem, size_t burstLength);

	double GetAndCalculateEndBurstTime(ADSPWeaponSystem weaponSystem, size_t burstLength);

	/*!\brief Не используется
	*  
	*
	* \warning Не используется
	*/
	void ResultsToCsv(std::map<size_t, double> resultsMap);

	void BallisticsFromLocalToGlobal(std::map<double, std::vector<InterpolatedTrajectoryParameters>>& ballistics, Transform weaponSystemTransform);

	///Последняя позиция беспилотника, для учета при стрельбе несколькими очередями
	glm::dvec3 lastUavPosition = glm::dvec3(0.0,0.0,0.0);

	friend class ExternalBallistics;
	friend class FireControlSystem;
	friend class RWS;

	//Тест методов из private
	friend class TestDistanceOfTargetProjectionXZ;
	friend class TestPointInTriangle;
	friend class TestFindHitPoint;
	friend class TestFindHitPoint100M;
	friend class TestRWS;

private:
	/// Метод для обеспечения работоспособности PointInTriangle
	double Sign(glm::dvec3 p1, glm::dvec3 p2, glm::dvec3 p3);

	/*!\brief Метод для определения точки в плоскости треугольника
	* 
	* \param hitPoint точка попадания
	* \param p1 вершина треугольника
	* \param p2 вершина треугольника
	* \param p3 вершина треугольника
	*/
	bool PointInTriangle(glm::dvec3 hitPoint, glm::dvec3 p1, glm::dvec3 p2, glm::dvec3 p3);

	/*!\brief Магнитуда проекции положения цели на плоскость земли
	* 
	* \param antiDroneSystemPosition координаты комплекса противодействия БПЛА
	* \param targetPosition координаты БПЛА
	* 
	* \return Длину проекции на плоскость земли (XZ)
	*/
	double FindDistanceOfTargetProjectionXZ(glm::dvec3 antiDroneSystemPosition, glm::dvec3 targetPosition);

	glm::dvec3 FindPointOnTrajectoryForDispersion(std::map<double, std::vector<InterpolatedTrajectoryParameters>>& interpolatedTrajectoryParameters, double dispersionDistance);

	/// Точка упреждения в 3D
	glm::dvec3 leadPoint;
	std::optional<glm::dvec3> leadPoint3D;
	///Число Пи
	const double pi = 3.1415926535;
	///Угловая минута
	double MOA;
	/*!\brief Окружность рассеивания на 100 метрах
	* 
	* \warning Не используется
	*/
	double spreadAt100Meters;
	/*!\brief Окружность рассеивания на 100 метрах при 1 МОА
	*
	* \warning Не используется
	*/
	double spreadAt100Meters1MOA;
	/*!\brief Координата (х) смещенной точки прицеливания
	*
	* \warning Не используется
	*/
	double xAimingPoint;
	/*!\brief Координата (y) смещенной точки прицеливания
	*
	* \warning Не используется
	*/
	double yAimingPoint;

	///Зарегистрированные попадания по БПЛА (координаты на картинной плоскости)
	std::vector<glm::dvec2> pointsOfImpact;
	
	/*!\brief Объект для работы с интерполяцией
	*
	* \warning TODO: В классе реализованы статичные методы, следовательно вызов объекта убрать
	*/
	Utilities interpol;

	///Количество поражений БПЛА (попаданий)
	size_t hitCount=0;
	///Частота поражения БПЛА
	double hitsFrequency;
	///Полетное время БПЛА
	double flightTime=0;
	///Время разворота турели в начале очереди
	double turretTime = 0;
	///Время начала очереди
	double burstStartTime=0;
	///Время конца очереди
	double burstEndTime=0;

	/*!\brief Временный вектор с данными проекций для оптимизации вычислений
	* 
	* Вектор хранит в себе данные о проекции БПЛА на каждый выстрел, например, если выстрелов 25, то элементов вектора будет 25\n
	* Сделано для того, чтобы не выполнять проецирование БПЛА на каждой итерации, которых минимум 1000
	*/
	std::vector<std::vector<ObjectGeometry::Triangle>>tempUavProjectionVector;

	/*!\brief Временный вектор с точками упреждения
	*
	* Вектор хранит в себе данные о точках упреждения на каждый выстрел, например, если выстрелов 25, то элементов вектора будет 25\n
	* Сделано для того, чтобы не вычислять ТУ на каждой итерации, которых минимум 1000
	*/
	std::vector<glm::dvec3> tempLeadPoint;

	/*!\brief Временный вектор с наклонной дальностью
	*
	* Вектор хранит в себе данные о наклонной дальности на каждый выстрел, например, если выстрелов 25, то элементов вектора будет 25\n
	* Сделано для того, чтобы не вычислять наклонную дальность на каждой итерации, которых минимум 1000
	*/
	std::vector<double> tempDistanceToTarget;

	///Дистанции стрельб (из эксперимента) (костыль для получения данных из map)
	std::vector<double> distance;
	///Сердцевинная полоса по оси (x) (из эксперимента) (костыль для получения данных из map)
	std::vector<double> dispersionHorizontal;
	///Сердцевинная полоса по оси (y) (из эксперимента) (костыль для получения данных из map)
	std::vector<double> dispersionVertical;
	///Сердцевинная полоса по оси (x) для дистанции от установки до цели
	double dispersionHorizontalForTargetDistance;
	///Сердцевинная полоса по оси (y) для дистанции от установки до цели
	double dispersionVerticalForTargetDistance;
	///Среднеквадратические отклонения для нормального закона распределения
	double sigmaX;
	///Среднеквадратические отклонения для нормального закона распределения
	double sigmaY;
	///Координаты точки прилета пули/снаряда в картинной плоскости
	glm::dvec2 hitPointCoordinates;

	///Сердцевинная полоса по оси (x) на 100м (из эксперимента) (костыль для получения данных из map)
	double dispersionHorizontal100M;
	///Сердцевинная полоса по оси (y) на 100м (из эксперимента) (костыль для получения данных из map)
	double dispersionVertical100M;

	//Счетчик для определения числа уничтожений БПЛА
	size_t destroyedCount3D = 0;

	//Частота уничтожений БПЛА
	double frequencyOfDestruction;
};


