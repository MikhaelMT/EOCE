#include "SmallArms.h"

#include <stdexcept>

void SmallArms::SetId(int id)
{
	this->id = id;
}

void SmallArms::SetName(std::string name)
{
	this->name = name;
}

void SmallArms::SetRateOfFire(double rateOfFire)
{
	this->rateOfFire = rateOfFire;
}

double const& SmallArms::GetId() const
{
	return id;
}

std::string const& SmallArms::GetName() const
{
	return name;
}

double const& SmallArms::GetRateOfFire() const
{
	return rateOfFire;
}

double SmallArms::GetTimeBetweenShots() const{
	return 60 / rateOfFire;
}

//void SmallArms::InsertEstimatedAngleOfIncidence(double distance, double angleOfIncidence)
//{
//	this-> estimatedAngleOfIncidence.insert(std::make_pair(distance, angleOfIncidence));
//}
//
//std::map<double, double> const& SmallArms::GetEstimatedAngleOfIncidence() const
//{
//	return estimatedAngleOfIncidence;
//}