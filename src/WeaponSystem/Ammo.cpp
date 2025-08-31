#include "Ammo.h"
#include "logger.h"
#include "Utilities.h"

void Ammo::SetId(int id)
{
	this->id = id;
}

void Ammo::SetName(std::string name)
{
	this->name = name;
}

void Ammo::SetCaliber(double caliber)
{
	this->caliber = caliber;
}

void Ammo::SetMaxRange(double maxRange)
{
	this->maxRange = maxRange;
}

void Ammo::SetMass(double mass)
{
	this->mass = mass;
}

void Ammo::SetMuzzleVelocity(double muzzleVelocity)
{
	this->muzzleVelocity = muzzleVelocity;
}

std::map<double, double>& Ammo::GetEstimatedTimeArrival() {
	return estimatedTimeToArrivalMap;
}

void Ammo::InsertEstimatedTimeToArrival(double distance, double estimatedTimeToArrival) {
	this->estimatedTimeToArrivalMap.insert(std::make_pair(distance, estimatedTimeToArrival));
}

void Ammo::InsertEstimatedAngleOfIncidence(double distance, double angleOfIncidence)
{
	this->estimatedAngleOfIncidence.insert(std::make_pair(distance, angleOfIncidence));
}

void Ammo::InsertMeasuresOfDispersion(double distance, double dispersionHorizontal, double dispersionVertical, double meanDeviationX, double meanDeviationY) {
		Logger::writeLog("Ammo::InsertMeasuresOfDispersion is running", spdlog::level::info);
		MeasuresOfDispersion measuresOfDispersion;
		measuresOfDispersion.dispersionHorizontal = dispersionHorizontal;
		measuresOfDispersion.dispersionVertical = dispersionVertical;
		measuresOfDispersion.meanDeviationX = meanDeviationX;
		measuresOfDispersion.meanDeviationY = meanDeviationY;
		this->measuresOfDispersionMap.insert(std::make_pair(distance, measuresOfDispersion));

}

void Ammo::ReplaceExistDispersionHorizontal(double distance, double dispersionHorizontal)
{
	Logger::writeLog("Ammo::ReplaceExistDispersionHorizontal is running", spdlog::level::info);
	MeasuresOfDispersion measuresOfDispersion;
	measuresOfDispersion.dispersionHorizontal = dispersionHorizontal;
	measuresOfDispersionMap.at(distance).dispersionHorizontal = dispersionHorizontal;
}

void Ammo::ReplaceExistDispersionVertical(double distance, double dispersionVertical)
{
	Logger::writeLog("Ammo::ReplaceExistDispersionVertical is running", spdlog::level::info);
	MeasuresOfDispersion measuresOfDispersion;
	measuresOfDispersion.dispersionVertical = dispersionVertical;
	measuresOfDispersionMap.at(distance).dispersionVertical = dispersionVertical;
}

void Ammo::ReplaceExistMeanDeviationX(double distance, double meanDeviationX)
{
	Logger::writeLog("Ammo::ReplaceExistMeanDeviationX is running", spdlog::level::info);
	MeasuresOfDispersion measuresOfDispersion;
	measuresOfDispersion.meanDeviationX = meanDeviationX;
	measuresOfDispersionMap.at(distance).meanDeviationX = meanDeviationX;
}

void Ammo::ReplaceExistMeanDeviationY(double distance, double meanDeviationY)
{
	Logger::writeLog("Ammo::ReplaceExistMeanDeviationY is running", spdlog::level::info);
	MeasuresOfDispersion measuresOfDispersion;
	measuresOfDispersion.meanDeviationY = meanDeviationY;
	measuresOfDispersionMap.at(distance).meanDeviationY = meanDeviationY;
}

double const& Ammo::GetId() const
{
	return id;
}

std::string const& Ammo::GetName() const
{
	return name;
}

double const& Ammo::GetCaliber() const
{
	return caliber;
}

double const& Ammo::GetMaxRange() const
{
	return maxRange;
}

double const& Ammo::GetMass() const
{
	return mass;
}

double const& Ammo::GetMuzzleVelocity() const
{
	return muzzleVelocity;
}

std::map<double, MeasuresOfDispersion> Ammo::SaveMeasuresOfDispersionToDB() const {
	return measuresOfDispersionMap;
}

std::map<double, MeasuresOfDispersion>& Ammo::LoadMeasuresOfDispersionFromDB() {
	return measuresOfDispersionMap;
}

double const& Ammo::GetDispersionHorizontal(double distance) const
{
	return measuresOfDispersionMap.at(distance).dispersionHorizontal;
}

double const& Ammo::GetDispersionVertical(double distance) const
{
	return measuresOfDispersionMap.at(distance).dispersionVertical;
}

double const& Ammo::GetMeanDeviationX(double distance) const
{
	return measuresOfDispersionMap.at(distance).meanDeviationX;
}

double const& Ammo::GetMeanDeviationY(double distance) const
{
	return measuresOfDispersionMap.at(distance).meanDeviationY;
}

std::map<double, MeasuresOfDispersion> const& Ammo::GetMeasuresOfDispersionMap() const
{
	return measuresOfDispersionMap;
}

std::map<double, double> const& Ammo::GetEstimatedTimeToArrivalMap() const 
{
	return estimatedTimeToArrivalMap;
}

double Ammo::GetEstimatedTimeToArrival(double distanceToTarget) {
	std::vector<double>distance;
	std::vector<double>ETA;
	
	for (auto iterator = estimatedTimeToArrivalMap.begin(); iterator != estimatedTimeToArrivalMap.end(); iterator++)
	{
		distance.push_back(iterator->first);
		ETA.push_back(iterator->second);
	}
	double result = Utilities::Interpol(distance, ETA, distanceToTarget, 4);
	return result;
//	return Utilities::Interpol(distance, ETA, distanceToTarget, 4);
}

std::map<double, double> const& Ammo::GetEstimatedAngleOfIncidenceMap() const
{
	return estimatedAngleOfIncidence;
}
