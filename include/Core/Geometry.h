#pragma once

#include <glm/glm.hpp>
#include "cereal/cereal.hpp"
#include <cereal/archives/json.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/access.hpp>

#include <vector>


class Attributes {
public:
	enum class Type {
		Armor,
		Module
	};
	enum class Module {
		NotDefined,
		Frame,
		FrameCritical,
		Engine,
		Rotor,
		Battery,
		Receiver,
		Transmitter,
		Controller
	};
	Module module;
	double armor;
};

//Шаблон сериализации кастомного типа данных Attributes
namespace cereal {
	template <class Archive>
	void serialize(Archive& ar, Attributes& attrs) {
		ar(attrs.armor, attrs.module);
	}
};

/// Структура хитбокса
struct AABB {
	glm::dvec3 vertexMin = glm::dvec3(0.0, 0.0, 0.0);
	glm::dvec3 vertexMax = glm::dvec3(0.0, 0.0, 0.0);
};

/// Класс для хранения параметров glTF
class ObjectGeometry : public Attributes {
public:
	ObjectGeometry();
	/// Не используется
	struct Polygon {
		std::vector<glm::dvec3> vertices;
	};
	class Triangle {
	public:
		glm::dvec3 vertex1 = glm::dvec3(0.0, 0.0, 0.0);
		glm::dvec3 vertex2 = glm::dvec3(0.0, 0.0, 0.0);
		glm::dvec3 vertex3 = glm::dvec3(0.0, 0.0, 0.0);
		size_t index;
		Attributes extra;
		Triangle() = default;
		Triangle(glm::dvec3 v1p, glm::dvec3 v2p, glm::dvec3 v3p) : vertex1(v1p), vertex2(v2p), vertex3(v3p) {}
		Triangle(glm::dvec3 v1p, glm::dvec3 v2p, glm::dvec3 v3p, size_t ind, Attributes attrs) : vertex1(v1p), vertex2(v2p), vertex3(v3p), index(ind), extra(attrs) {}
	private:
		//Шаблон сериализации данных для сохранения/загрузки данных в/из JSON 
		friend cereal::access;
		///Шаблон сериализации данных для сохранения/загрузки данных в/из JSON 
		template <class Archive>
		void serialize(Archive& archive) {
			archive(vertex1, vertex2, vertex3, index, extra);
		}
	};

	static std::vector<ObjectGeometry::Triangle> GetGeometryFromGLTFFile(std::string filename);
private:
	static std::string ModuleToString(Module module);
	static std::string TypeToString(Type module);
	static Module StringToModule(std::string moduleString);
};