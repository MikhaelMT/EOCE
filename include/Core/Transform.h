#pragma once

#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"

#include <iostream>
#include <cctype>

///Класс хранящий информацию о геометрических параметрах объекта
class Transform {
public:
	/*!\brief Система координат
	* 
	* \param Worlds Мировая система координат
	* \param Self Локальная система координат
	*/
	enum class Space {
		Worlds, Self
	};
	Transform() = default;
	///Вектор скорости, магнитуда которого в м/с
	glm::dvec3 linearVelocity = glm::dvec3(0.0, 0.0, 0.0);
	///Позиция в глобальной системе координат
	glm::dvec3 position = glm::dvec3(0.0, 0.0, 0.0);
	///Углы поворота в евклидовом 3-х мерном пространстве
	///Используется порядок ZXY вращения?
	glm::dvec3 eulerAngles = glm::vec3(0.0, 0.0, 0.0);
	
	glm::dvec3 localAxisX = glm::vec3(1.0, 0.0, 0.0);
	glm::dvec3 localAxisY = glm::vec3(0.0, 1.0, 0.0);
	glm::dvec3 localAxisZ = glm::vec3(0.0, 0.0, 1.0);
	glm::dquat quaternion = glm::dquat(1.0,0.0,0.0,0.0);
	///Функция преобразования угла поворота в кватернион
	void RotationToQuat(double angleDegrees, const glm::dvec3 rotationAxis);
	void ResetRotation();
	
private:
	///Функция вращения локальных осей
	void rotateLocalAxis();
};