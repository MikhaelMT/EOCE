#pragma once

#include <string>
#include <map>

#include <cereal/access.hpp>
#include <cereal/types/map.hpp>

///Класс для работы с рассеиванием, как отдельным типом данных
class MeasuresOfDispersion {
public:
	double dispersionHorizontal;
	double dispersionVertical;
	//Срединное отклонение по X
	double meanDeviationX;
	//Срединное отклонение по Y
	double meanDeviationY;
private:
	friend cereal::access;
	template <class Archive>
	void serialize(Archive& archive) {
		archive(dispersionHorizontal, dispersionVertical, meanDeviationX, meanDeviationY);
	}
};

//TODO Дополнить информацией из внешней баллистики

///Класс патрона
class Ammo {

public:
	void SetId(int id);
	void SetName(std::string name);
	void SetCaliber(double caliber);
	void SetMaxRange(double maxRange);
	void SetMass(double mass);
	void SetMuzzleVelocity(double muzzleVelocity);
	std::map<double, double>& GetEstimatedTimeArrival();
	///Метод для заполнения переменной estimatedTimeToArrival
	void InsertEstimatedTimeToArrival(double distance, double estimatedTimeToArrival);
	///Метод для заполнения переменной estimatedAngleOfIncidence
	void InsertEstimatedAngleOfIncidence(double distance, double angleOfIncidence);

	//===================================================
	///Метод для заполнения переменной measuresOfDispersionMap
	void InsertMeasuresOfDispersion(double distance, double dispersionHorizontal, double dispersionVertical, double meanDeviationX, double meanDeviationY);
	void ReplaceExistDispersionHorizontal(double distance, double dispersionHorizontal);
	void ReplaceExistDispersionVertical(double distance, double dispersionVertical);
	void ReplaceExistMeanDeviationX(double distance, double meanDeviationX);
	void ReplaceExistMeanDeviationY(double distance, double meanDeviationY);
	//===================================================

	double const& GetId() const;
	std::string const& GetName() const;
	double const& GetCaliber() const;
	double const& GetMaxRange() const;
	double const& GetMass() const;
	double const& GetMuzzleVelocity() const;
	
	//!\return measuresOfDispersionMap
	std::map<double, MeasuresOfDispersion> SaveMeasuresOfDispersionToDB() const;
	//!\return measuresOfDispersionMap
	std::map<double, MeasuresOfDispersion>& LoadMeasuresOfDispersionFromDB();
	
	double const& GetDispersionHorizontal(double distance) const;
	double const& GetDispersionVertical(double distance) const;
	double const& GetMeanDeviationX(double distance) const;
	double const& GetMeanDeviationY(double distance) const;
	std::map<double, MeasuresOfDispersion> const& GetMeasuresOfDispersionMap() const;

	std::map<double, double> const& GetEstimatedTimeToArrivalMap() const;
	/*!\brief Метод для получения времени полета пули
	* 
	* \warning Перед использованием метода необходимо заполнить переменную estimatedTimeToArrivalMap\n
	* \warning Для получения времени полета пули используется метод интерполяции полинома 4 порядка
	*/
	double GetEstimatedTimeToArrival(double distanceToTarget);
	std::map<double, double> const& GetEstimatedAngleOfIncidenceMap() const;




private:

	int id;
	std::string name;
	double caliber;
	double maxRange;
	double mass;
	double muzzleVelocity;
	std::map<double, double> estimatedTimeToArrivalMap;
	std::map<double, MeasuresOfDispersion> measuresOfDispersionMap;
	std::map<double, double> estimatedAngleOfIncidence;

	//Шаблон сериализации данных для сохранения/загрузки данных в/из JSON 
	friend cereal::access;
	template <class Archive>
	void serialize(Archive& archive) {
		archive(measuresOfDispersionMap, estimatedTimeToArrivalMap, estimatedAngleOfIncidence);
	}
};