#include "Transform.h"

void Transform::RotationToQuat(double angleDegrees, const glm::dvec3 rotationAxis)
{
	glm::dvec3 normalizedAxis = glm::normalize(rotationAxis);
	quaternion = glm::angleAxis(glm::radians(angleDegrees), normalizedAxis) * quaternion;
	rotateLocalAxis();
}

void Transform::ResetRotation()
{
	quaternion = glm::dquat(1.0, 0.0, 0.0, 0.0);
	localAxisX = glm::dvec3(0.0, 0.0, 0.0);
	localAxisY = glm::dvec3(0.0, 0.0, 0.0);
	localAxisZ = glm::dvec3(0.0, 0.0, 0.0);
}

void Transform::rotateLocalAxis()
{
	localAxisX = glm::dvec4(localAxisX, 0.0) * quaternion;
	localAxisY = glm::dvec4(localAxisY, 0.0) * quaternion;
	localAxisZ = glm::dvec4(localAxisZ, 0.0) * quaternion;
}
