#pragma once

#include <vector>
#include <string>

#include "parse_stl.h"
#include "stl_reader.h"

#include "cereal/cereal.hpp"
#include <cereal/archives/json.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/access.hpp>
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/vector_angle.hpp>

#include "Geometry.h"
#include "Transform.h"

/////Класс для хранения геометрии
//class ObjectGeometry {
//public:
//	///Класс для хранения геометрии треугольника
//	class Triangle {
//	public:
//		glm::dvec3 vertex1 = glm::dvec3(0.0, 0.0, 0.0);
//		glm::dvec3 vertex2 = glm::dvec3(0.0, 0.0, 0.0);
//		glm::dvec3 vertex3 = glm::dvec3(0.0, 0.0, 0.0);
//		Triangle() = default;
//		Triangle(glm::dvec3 v1p, glm::dvec3 v2p, glm::dvec3 v3p) : vertex1(v1p), vertex2(v2p), vertex3(v3p) {}
//	private:
//		//Шаблон сериализации данных для сохранения/загрузки данных в/из JSON 
//		friend cereal::access;
//		template <class Archive>
//		void serialize(Archive& archive) {
//			archive(vertex1, vertex2, vertex3);
//		}
//		
//	};
//};

//Шаблон сериализации кастомного типа данных dvec3
namespace cereal {
	template <class Archive>
	void serialize(Archive& ar, glm::dvec3& vec) {
		ar(vec.x, vec.y, vec.z);
	}
};

/*!\brief Класс БПЛА
*/
class UAV
{

public:
	enum class FileType {
		STL,
		GLTF
	};

	UAV();
	///Параметр для взаимодействия с геометрией, поворотами, скоростью и т.д.
	Transform transform;
	void SetId(int id);
	int const& GetId() const;
	void SetName(std::string name);
	std::string const& GetName() const;
	void SetMaxSpeed(double maxSpeed);
	double const& GetMaxSpeed() const;
	void SetAcceleration(double acceleration);
	double const& GetAcceleration() const;
	void SetMass(double mass);
	double const& GetMass() const;
	void SetPitchingMoment(double pitchingMoment);
	double const& GetPitchingMoment() const;
	void SetYawMoment(double yawMoment);
	double const& GetYawMoment() const;
	void SetRollMoment(double rollMoment);
	double const& GetRollMoment() const;

	///Метод для переноса центра геометрии на координату 0, 0, 0
	void SetWorldPosition();
	///Метод для переноса центра геометрии на координату worldPosition
	void SetWorldPosition(glm::dvec3 worldPosition);
	/*!\brief Считывает данные геометрии с файла .stl
	* \warning Перед вызовом, необходимо указать название файла при помощи SetFileName
	*/
	void SetGeometryProperties(FileType filetype);
	///Метод для поворота геометрии на заданную матрицу
	void RotateGeometry(glm::dmat4 rotationMatrix);

	/// Не реализовано
	//Поворот ZXY вокруг мировой системы координат или локальной системы координат
	//Применяет поворот на eulerAngles.z градусов вокруг оси Z, eulerAngles.x градусов вокруг оси X и eulerAngles.y градусов вокруг оси Y(в указанном порядке).
	void RotateGeometry(glm::dvec3 eulerAngles, Transform::Space space= Transform::Space::Self);
	/// Не реализовано
	//Поворачивает объект вокруг заданной оси на число градусов, определяемое заданным углом.
	void RotateGeometry(glm::dvec3 axis, double angle, Transform::Space space= Transform::Space::Self);
	/// Не реализовано
	//Поворот с использованием кватерниона
	void RotateGeometry(glm::dvec4 quaternion);
	/*!\brief Метод для задания имени файла
	* 
	* \warning Обязателен перед вызовом функции SetGeometryProperties
	*
	*/
	void SetFileName(std::string uavFileName);
	/*!\brief Метод получения точек геометрии БПЛА относительно геометрического центра.
	* 
	* Начало координат лежит в геометрическом центре БПЛА (центр масс)\n
	* Ось Z направлена вдоль продольной оси(оси фюзеляжа), так, чтобы нос БПЛА смотрел в направлении -Z
	*/
	std::vector<ObjectGeometry::Triangle> GetUavLocalObjectGeometry();

	std::vector<ObjectGeometry::Triangle> GetUavWorldObjectGeometry();
	/// Метод для изменения хитбокса
	void UpdateAABB();
	///Метод перевода координат геометрии из uavLocalObjectGeometry в uavWorldObjectGeometryProperties
	void UpdateGeometry();
	/*!\brief Геттер для получения данных о спроецированной геометрии
	* 
	* \warning Перед вызовом необходимо выполнить ProjectionOnPosition
	*/
	std::vector<ObjectGeometry::Triangle> GetUavProjectionObjectGeometryProperties();

	Transform const& GetTransform() const;
	AABB GetAABB() const;
	/*!\brief Метод проецирования мировых координат геометрии на плоскость
	* 
	* \param viewPosition Координата точки лежащей на плоскости (картинной плоскости), в качестве параметра используются координаты комплекса поражения
	* \param leadPoint Координата точки упреждения, в данном методе является нормалью плоскости
	* 
	* Метод записывает данные о координатах спроецированной геометрии на 2D плоскость (XY оси) 
	*/
	void ProjectionOnPosition(glm::dvec3 &viewPosition, glm::dvec3 &leadPoint);
	///Временная функция для отладки точек проекции
	void DebugDisplay();
	///Точка упреждения спроецированная на картинную плоскость
	glm::dvec3 projectedLeadPoint;
private:
	
	int id;
	std::string name;
	double maxSpeed;
	double acceleration;
	double mass;
	double pitchingMoment;
	double yawMoment;
	double rollMoment;
	//MAX_SPEED, ACCELERATION, MASS, PITCHING_MOMENT, YAW_MOMENT, ROLL_MOMENT, _3D_MODEL

	
protected:
	double takeOffWeight;//Взлетная масса, кг
	double flightHeight;//Высота полета, м
	double flightVelocity;//Скорость полета, м/с
	double wingspan;//Размах крыльев, м
	double uavHeight;//Высота БПЛА,м

private:
	AABB aabb;
	std::vector<ObjectGeometry::Triangle>uavLocalObjectGeometryProperties;
	glm::dvec3 xAxis;
	glm::dvec3 yAxis;
	glm::dvec3 zAxis;
	glm::dvec3 xAxisOnProjection;
	glm::dvec3 yAxisOnProjection;
	glm::dvec3 zAxisOnProjection;
	std::vector<ObjectGeometry::Triangle>uavWorldObjectGeometryProperties;
	std::vector<ObjectGeometry::Triangle>uavProjectionObjectGeometryProperties;
	glm::dvec3 uavProjectedCenter;
	std::string uavFileName;

	//Шаблон сериализации данных для сохранения/загрузки данных в/из JSON 
	friend cereal::access;
	template <class Archive>
	void serialize(Archive& archive) {
		archive(uavLocalObjectGeometryProperties);
	}

};

