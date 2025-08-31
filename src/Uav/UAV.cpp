#include "UAV.h"
#include "logger.h"
#include <iostream>
#include <chrono>

#include <omp.h>

#include "CSVWriter.h"

UAV::UAV()
{
	
}

void UAV::SetId(int id) {
	this->id = id;
}

int const& UAV::GetId() const {
	return id;
}

void UAV::SetName(std::string name) {
	this->name = name;
}

std::string const& UAV::GetName() const {
	return name;
}

void UAV::SetMaxSpeed(double maxSpeed) {
	this->maxSpeed = maxSpeed;
}

double const& UAV::GetMaxSpeed() const {
	return maxSpeed;
}


void UAV::SetAcceleration(double acceleration) {
	this->acceleration = acceleration;
}

double const& UAV::GetAcceleration() const {
	return acceleration;
}

void UAV::SetMass(double mass) {
	this->mass = mass;
}

double const& UAV::GetMass() const {
	return mass;
}

void UAV::SetPitchingMoment(double pitchingMoment) {
	this->pitchingMoment = pitchingMoment;
}

double const& UAV::GetPitchingMoment() const {
	return pitchingMoment;
}

void UAV::SetYawMoment(double yawMoment) {
	this->yawMoment = yawMoment;
}

double const& UAV::GetYawMoment() const {
	return yawMoment;
}

void UAV::SetRollMoment(double rollMoment) {
	this->rollMoment = rollMoment;
}

double const& UAV::GetRollMoment() const {
	return rollMoment;
}

void UAV::SetWorldPosition()
{
	transform.position = glm::dvec3(0.0, 0.0, 0.0);
	xAxis = glm::dvec3(1.0, 0.0, 0.0);
	yAxis = glm::dvec3(0.0, 1.0, 0.0);
	zAxis = glm::dvec3(0.0, 0.0, 1.0);
	UpdateGeometry();
}

void UAV::SetWorldPosition(glm::dvec3 worldPosition)
{
	transform.position = worldPosition;
	xAxis = transform.position + glm::dvec3(1.0, 0.0, 0.0);
	yAxis = transform.position + glm::dvec3(0.0, 1.0, 0.0);
	zAxis = transform.position + glm::dvec3(0.0, 0.0, 1.0);
	UpdateGeometry();
}

void UAV::RotateGeometry(glm::dvec3 axis, double angle, Transform::Space space)
{
	switch (space)
	{
	case Transform::Space::Worlds:
		transform.RotationToQuat(angle, axis);
		for (int i = 0; i < uavLocalObjectGeometryProperties.size(); ++i)
		{
			glm::dvec3& projectedVertex1 = uavLocalObjectGeometryProperties[i].vertex1;
			glm::dvec3& projectedVertex2 = uavLocalObjectGeometryProperties[i].vertex2;
			glm::dvec3& projectedVertex3 = uavLocalObjectGeometryProperties[i].vertex3;

			//Вращение геометрии сначала вокруг глобальной оси Y, затем вокруг глобальной оси X
			projectedVertex1 = transform.quaternion * glm::dvec4(projectedVertex1, 1.0);
			projectedVertex2 = transform.quaternion * glm::dvec4(projectedVertex2, 1.0);
			projectedVertex3 = transform.quaternion * glm::dvec4(projectedVertex3, 1.0);
		}
		UpdateGeometry();
		break;
	case Transform::Space::Self:
		break;
	default:
		break;
	}
}

void UAV::SetFileName(std::string uavFileName)
{ 
	this->uavFileName = uavFileName;
}

std::vector<ObjectGeometry::Triangle> UAV::GetUavLocalObjectGeometry()
{
	return uavLocalObjectGeometryProperties;
}

std::vector<ObjectGeometry::Triangle> UAV::GetUavWorldObjectGeometry()
{
	return uavWorldObjectGeometryProperties;
}

void UAV::UpdateAABB()
{
	Logger::writeLog("UAV::UpdateAABB is running", spdlog::level::info);

	aabb.vertexMin = uavLocalObjectGeometryProperties.at(0).vertex1;
	aabb.vertexMax = uavLocalObjectGeometryProperties.at(0).vertex1;

	if (uavWorldObjectGeometryProperties.empty()) {
		for (const auto& element : uavLocalObjectGeometryProperties) {
			ObjectGeometry::Triangle triangle(transform.position + element.vertex1, transform.position + element.vertex2, transform.position + element.vertex3);

			aabb.vertexMin.x = std::min(aabb.vertexMin.x, triangle.vertex1.x);
			aabb.vertexMin.x = std::min(aabb.vertexMin.x, triangle.vertex2.x);
			aabb.vertexMin.x = std::min(aabb.vertexMin.x, triangle.vertex3.x);
			aabb.vertexMin.y = std::min(aabb.vertexMin.y, triangle.vertex1.y);
			aabb.vertexMin.y = std::min(aabb.vertexMin.y, triangle.vertex2.y);
			aabb.vertexMin.y = std::min(aabb.vertexMin.y, triangle.vertex3.y);
			aabb.vertexMin.z = std::min(aabb.vertexMin.z, triangle.vertex1.z);
			aabb.vertexMin.z = std::min(aabb.vertexMin.z, triangle.vertex2.z);
			aabb.vertexMin.z = std::min(aabb.vertexMin.z, triangle.vertex3.z);

			aabb.vertexMax.x = std::max(aabb.vertexMax.x, triangle.vertex1.x);
			aabb.vertexMax.x = std::max(aabb.vertexMax.x, triangle.vertex2.x);
			aabb.vertexMax.x = std::max(aabb.vertexMax.x, triangle.vertex3.x);
			aabb.vertexMax.y = std::max(aabb.vertexMax.y, triangle.vertex1.y);
			aabb.vertexMax.y = std::max(aabb.vertexMax.y, triangle.vertex2.y);
			aabb.vertexMax.y = std::max(aabb.vertexMax.y, triangle.vertex3.y);
			aabb.vertexMax.z = std::max(aabb.vertexMax.z, triangle.vertex1.z);
			aabb.vertexMax.z = std::max(aabb.vertexMax.z, triangle.vertex2.z);
			aabb.vertexMax.z = std::max(aabb.vertexMax.z, triangle.vertex3.z);
		}
	}
	else {
		for (int i = 0; i < uavLocalObjectGeometryProperties.size(); ++i) {
			ObjectGeometry::Triangle triangle(
				transform.position + uavLocalObjectGeometryProperties.at(i).vertex1,
				transform.position + uavLocalObjectGeometryProperties.at(i).vertex2,
				transform.position + uavLocalObjectGeometryProperties.at(i).vertex3);

			aabb.vertexMin.x = std::min(aabb.vertexMin.x, triangle.vertex1.x);
			aabb.vertexMin.x = std::min(aabb.vertexMin.x, triangle.vertex2.x);
			aabb.vertexMin.x = std::min(aabb.vertexMin.x, triangle.vertex3.x);
			aabb.vertexMin.y = std::min(aabb.vertexMin.y, triangle.vertex1.y);
			aabb.vertexMin.y = std::min(aabb.vertexMin.y, triangle.vertex2.y);
			aabb.vertexMin.y = std::min(aabb.vertexMin.y, triangle.vertex3.y);
			aabb.vertexMin.z = std::min(aabb.vertexMin.z, triangle.vertex1.z);
			aabb.vertexMin.z = std::min(aabb.vertexMin.z, triangle.vertex2.z);
			aabb.vertexMin.z = std::min(aabb.vertexMin.z, triangle.vertex3.z);

			aabb.vertexMax.x = std::max(aabb.vertexMax.x, triangle.vertex1.x);
			aabb.vertexMax.x = std::max(aabb.vertexMax.x, triangle.vertex2.x);
			aabb.vertexMax.x = std::max(aabb.vertexMax.x, triangle.vertex3.x);
			aabb.vertexMax.y = std::max(aabb.vertexMax.y, triangle.vertex1.y);
			aabb.vertexMax.y = std::max(aabb.vertexMax.y, triangle.vertex2.y);
			aabb.vertexMax.y = std::max(aabb.vertexMax.y, triangle.vertex3.y);
			aabb.vertexMax.z = std::max(aabb.vertexMax.z, triangle.vertex1.z);
			aabb.vertexMax.z = std::max(aabb.vertexMax.z, triangle.vertex2.z);
			aabb.vertexMax.z = std::max(aabb.vertexMax.z, triangle.vertex3.z);
		}
	}
}

void UAV::UpdateGeometry()
{
	Logger::writeLog("UAV::UpdateGeometry is running", spdlog::level::info);

	if (uavWorldObjectGeometryProperties.empty()) {
		for (const auto& element : uavLocalObjectGeometryProperties) {
			ObjectGeometry::Triangle triangle(transform.position + element.vertex1, transform.position + element.vertex2, transform.position + element.vertex3, element.index, element.extra);
			uavWorldObjectGeometryProperties.push_back(triangle);
		}
	}
	else {
		for (int i = 0; i < uavLocalObjectGeometryProperties.size(); ++i) {
			ObjectGeometry::Triangle triangle(
				transform.position + uavLocalObjectGeometryProperties.at(i).vertex1,
				transform.position + uavLocalObjectGeometryProperties.at(i).vertex2,
				transform.position + uavLocalObjectGeometryProperties.at(i).vertex3,
				uavLocalObjectGeometryProperties.at(i).index, 
				uavLocalObjectGeometryProperties.at(i).extra);
			uavWorldObjectGeometryProperties.at(i) = triangle;
		}
	}
	
	UpdateAABB();
}

std::vector<ObjectGeometry::Triangle> UAV::GetUavProjectionObjectGeometryProperties() {
	return uavProjectionObjectGeometryProperties;
}

Transform const& UAV::GetTransform() const {
	return transform;
}

AABB UAV::GetAABB() const
{
	return aabb;
}

//Проекция при отображении будет направлена не в правильную сторону
//Вращение проекции происходит сначала по глобальной оси Y, затем по глобальной оси X
void UAV::ProjectionOnPosition(glm::dvec3& viewPosition, glm::dvec3& leadPoint)
{
	Logger::writeLog("UAV::ProjectionOnPosition is running", spdlog::level::info);

	//Реализовано как ортогональная проекция точек на плоскость

	//Проецируем точки на плоскость, через нормаль и точку плоскости, направленную на центр тела
	//и через дистанцию до плоскости 

	glm::dvec3 pointOnPlane(viewPosition); // A point on the plane
	glm::dvec3 normal = transform.position;

	glm::dvec3 normalizedNormal = glm::normalize(normal);
	glm::dvec3 pointToPlane = transform.position - pointOnPlane;

	// Distance between two vectors
	double distance;
	if (uavProjectionObjectGeometryProperties.empty()) {

		for (int i = 0; i < uavWorldObjectGeometryProperties.size(); ++i)
		{
			glm::dvec3& vertex1 = uavWorldObjectGeometryProperties[i].vertex1;
			glm::dvec3& vertex2 = uavWorldObjectGeometryProperties[i].vertex2;
			glm::dvec3& vertex3 = uavWorldObjectGeometryProperties[i].vertex3;

			distance = glm::dot(vertex1, normalizedNormal);
			glm::dvec3 projectedVertex1 = vertex1 - distance * normalizedNormal;

			distance = glm::dot(vertex2, normalizedNormal);
			glm::dvec3 projectedVertex2 = vertex2 - distance * normalizedNormal;

			distance = glm::dot(vertex3, normalizedNormal);
			glm::dvec3 projectedVertex3 = vertex3 - distance * normalizedNormal;

			uavProjectionObjectGeometryProperties.push_back(ObjectGeometry::Triangle(projectedVertex1,
				projectedVertex2, projectedVertex3));
		}
	}
	else {
		for (int i = 0; i < uavWorldObjectGeometryProperties.size(); ++i)
		{
			glm::dvec3& vertex1 = uavWorldObjectGeometryProperties[i].vertex1;
			glm::dvec3& vertex2 = uavWorldObjectGeometryProperties[i].vertex2;
			glm::dvec3& vertex3 = uavWorldObjectGeometryProperties[i].vertex3;

			distance = glm::dot(vertex1, normalizedNormal);
			glm::dvec3 projectedVertex1 = vertex1 - distance * normalizedNormal;

			distance = glm::dot(vertex2, normalizedNormal);
			glm::dvec3 projectedVertex2 = vertex2 - distance * normalizedNormal;

			distance = glm::dot(vertex3, normalizedNormal);
			glm::dvec3 projectedVertex3 = vertex3 - distance * normalizedNormal;

			uavProjectionObjectGeometryProperties[i] = ObjectGeometry::Triangle(projectedVertex1,
				projectedVertex2, projectedVertex3);
		}
	}

	distance = glm::dot(leadPoint, normalizedNormal);
	projectedLeadPoint = leadPoint - distance * normalizedNormal;

	//Cross product векторов, скалярное произведение  векторов
	//С помощью формулы определяем перпендикуляр осей z и y
	xAxisOnProjection = glm::cross(normalizedNormal, glm::dvec3(0.0, 1.0, 0.0));
	xAxisOnProjection = glm::normalize(xAxisOnProjection);
	//Осью z проекции является вектор направления 
	zAxisOnProjection = normalizedNormal;

	//Проверка на минус?
	
	//Осью Y является перпендикуляр осей x и z
	yAxisOnProjection = glm::cross(xAxisOnProjection, zAxisOnProjection);

	distance = glm::dot(transform.position, normalizedNormal);
	uavProjectedCenter = transform.position - distance * normalizedNormal;

	//Нахождение угла на который будем вращать геометрию вокруг оси Y
	double yAxisRotationAngle = glm::orientedAngle(xAxisOnProjection, glm::dvec3(1.0, 0.0, 0.0), glm::dvec3(0.0, 1.0, 0.0));
	glm::dmat4 rotationY = glm::rotate(glm::dmat4(1.0), yAxisRotationAngle, glm::dvec3(0.0, 1.0, 0.0)); // Rotate around Y-axis
	//Вращение локальных осей вокруг глобальной Y
	xAxisOnProjection = glm::dvec3(rotationY * glm::dvec4(xAxisOnProjection, 1.0));
	yAxisOnProjection = glm::dvec3(rotationY * glm::dvec4(yAxisOnProjection, 1.0));
	zAxisOnProjection = glm::dvec3(rotationY * glm::dvec4(zAxisOnProjection, 1.0));

	//Нахождение угла на который будем вращать геометрию вокруг глобальной оси X
	double xAxisRotationAngle = glm::orientedAngle(yAxisOnProjection, glm::dvec3(0.0, 1.0, 0.0), glm::dvec3(1.0, 0.0, 0.0));
	glm::dmat4 rotationX = glm::rotate(glm::dmat4(1.0), xAxisRotationAngle, glm::dvec3(1.0, 0.0, 0.0)); // Rotate around X-axis
	//Вращение локальных осей вокруг X
	yAxisOnProjection = glm::dvec3(rotationX * glm::dvec4(yAxisOnProjection, 1.0));
	xAxisOnProjection = glm::dvec3(rotationX * glm::dvec4(xAxisOnProjection, 1.0));
	zAxisOnProjection = glm::dvec3(rotationX * glm::dvec4(zAxisOnProjection, 1.0));

#pragma omp parallel for
	for (int i = 0; i < uavWorldObjectGeometryProperties.size(); ++i)
	{
		glm::dvec3 &projectedVertex1 = uavProjectionObjectGeometryProperties[i].vertex1;
		glm::dvec3 &projectedVertex2 = uavProjectionObjectGeometryProperties[i].vertex2;
		glm::dvec3 &projectedVertex3 = uavProjectionObjectGeometryProperties[i].vertex3;
		
		//Вращение геометрии сначала вокруг глобальной оси Y, затем вокруг глобальной оси X
		projectedVertex1 = glm::dvec3(rotationY * glm::dvec4(projectedVertex1, 1.0));
		projectedVertex2 = glm::dvec3(rotationY * glm::dvec4(projectedVertex2, 1.0));
		projectedVertex3 = glm::dvec3(rotationY * glm::dvec4(projectedVertex3, 1.0));
		
		projectedVertex1 = glm::dvec3(rotationX * glm::dvec4(projectedVertex1, 1.0));
		projectedVertex2 = glm::dvec3(rotationX * glm::dvec4(projectedVertex2, 1.0));
		projectedVertex3 = glm::dvec3(rotationX * glm::dvec4(projectedVertex3, 1.0));
	}
	projectedLeadPoint = glm::dvec3(rotationY * glm::dvec4(projectedLeadPoint, 1.0));
	projectedLeadPoint = glm::dvec3(rotationX * glm::dvec4(projectedLeadPoint, 1.0));
}

void UAV::DebugDisplay()
{
	CSVWriter projectionCoords;
	for (int i = 0; i < uavProjectionObjectGeometryProperties.size(); ++i)
	{
		/*uavProjectionObjectGeometryProperties[i].vertex1=uavProjectionObjectGeometryProperties[i].vertex1 + glm::dvec3(uavProjectedCenter);
		uavProjectionObjectGeometryProperties[i].vertex2=uavProjectionObjectGeometryProperties[i].vertex2 + glm::dvec3(uavProjectedCenter);
		uavProjectionObjectGeometryProperties[i].vertex3=uavProjectionObjectGeometryProperties[i].vertex3 + glm::dvec3(uavProjectedCenter);*/


		projectionCoords.newRow() << uavProjectionObjectGeometryProperties[i].vertex1.x << uavProjectionObjectGeometryProperties[i].vertex1.y;
		projectionCoords.newRow() << uavProjectionObjectGeometryProperties[i].vertex2.x << uavProjectionObjectGeometryProperties[i].vertex2.y;
		projectionCoords.newRow() << uavProjectionObjectGeometryProperties[i].vertex3.x << uavProjectionObjectGeometryProperties[i].vertex3.y;

	
	}
	projectionCoords.writeToFile("projectionCoords.csv", false);

}

void UAV::SetGeometryProperties(FileType filetype)
{
	switch (filetype) {
	case FileType::STL:
		try {
			stl_reader::StlMesh <double, unsigned int> mesh(uavFileName);

			for (size_t itri = 0; itri < mesh.num_tris(); ++itri) {
				glm::dvec3 vertex1 = glm::dvec3(0.0, 0.0, 0.0);
				glm::dvec3 vertex2 = glm::dvec3(0.0, 0.0, 0.0);
				glm::dvec3 vertex3 = glm::dvec3(0.0, 0.0, 0.0);
				for (size_t icorner = 0; icorner < 3; ++icorner) {
					const double* c = mesh.tri_corner_coords(itri, icorner);
					switch (icorner)
					{
					case 0:
						vertex1.x = c[0];
						vertex1.y = c[1];
						vertex1.z = c[2];
						break;
					case 1:
						vertex2.x = c[0];
						vertex2.y = c[1];
						vertex2.z = c[2];
						break;
					case 2:
						vertex3.x = c[0];
						vertex3.y = c[1];
						vertex3.z = c[2];
						break;
					default:
						break;
					}
				}
				uavLocalObjectGeometryProperties.push_back(ObjectGeometry::Triangle(vertex1, vertex2, vertex3));
			}
		}
		catch (std::exception& e) {
			std::cout << e.what() << std::endl;
		}
		break;
	case FileType::GLTF:
		uavLocalObjectGeometryProperties = ObjectGeometry::GetGeometryFromGLTFFile(uavFileName);
		break;
	default:
		throw ("error");
		break;
	}
}

void UAV::RotateGeometry(glm::dmat4 rotationMatrix)
{
	Logger::writeLog("UAV::RotateGeometry is running", spdlog::level::info);

	for (int i = 0; i < uavLocalObjectGeometryProperties.size(); ++i)
	{
		glm::dvec3& rotatedVertex1 = uavLocalObjectGeometryProperties[i].vertex1;
		glm::dvec3& rotatedVertex2 = uavLocalObjectGeometryProperties[i].vertex2;
		glm::dvec3& rotatedVertex3 = uavLocalObjectGeometryProperties[i].vertex3;

		rotatedVertex1 = glm::dvec3(rotationMatrix * glm::dvec4(rotatedVertex1, 1.0));
		rotatedVertex2 = glm::dvec3(rotationMatrix * glm::dvec4(rotatedVertex2, 1.0));
		rotatedVertex3 = glm::dvec3(rotationMatrix * glm::dvec4(rotatedVertex3, 1.0));
	}
}
