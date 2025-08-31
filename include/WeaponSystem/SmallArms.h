#pragma once

#include <string>
#include <map>

/// Класс стрелкового вооружени¤
class SmallArms {
public:
	void SetId(int id);
	void SetName(std::string name);
	void SetRateOfFire(double rateOfFire);
	//void InsertEstimatedAngleOfIncidence(double distance, double angleOfIncidence);

	double const& GetId() const;
	std::string const& GetName() const;
	double const& GetRateOfFire() const;

	/*!\brief ћетод дл¤ получени¤ времени между выстрелами
	* 
	* \warning ѕеред использованием необходимо выполнить функцию SetRateOfFire
	*/
	double GetTimeBetweenShots() const;

	//std::map<double, double> const& GetEstimatedAngleOfIncidence() const;

private:

	int id;
	std::string name;
	double rateOfFire;

};