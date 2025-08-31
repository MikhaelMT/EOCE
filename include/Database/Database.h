#pragma once

#include <iostream>
#include <string>
#include <map>

#include "sqlite3.h"

#include "RWS.h"
#include "SmallArms.h"
#include "Ammo.h"
#include "UAV.h"

struct SmallArmsTableData;
struct AmmoTableData;
struct AircraftTableData;

//Текст в программе используется в кодировке cp1251, но в базе данных хранится Utf-8
//При добавлении и изменении функций необходимо учитывать кодировку текстовых файлов
//Updated: Текст в программе в кодировке UTF-8, но функции перевода кодировок остались, возможны проблемы с совместимостью

/// Класс взаимодействия с базой данных
class Database
{

public:
	///При создании объекта происходит подключение базы данных
	Database();

	///Ввод строки в таблицу стрелкового вооружения
	void InsertSmallArmsTable(std::string name, double rateOfFire);
	///Ввод строки в таблицу ДУБМ 
	void InsertRWSTable(std::string name, double horizontalRotationSpeed, double verticalRotationSpeed);
	///Ввод строки в таблицу патрона 
	void InsertAmmoTable(std::string name, double caliber, double maxRange, double mass,
		double muzzleVelocity, Ammo ammo);
	///Ввод строки в таблицу БПЛА 
	void InsertAircraftTable(std::string name, double maxSpeed, double acceleration, double mass, double pitchingMoment, double yawMoment, double rollMoment, UAV uav);
	//====================================================================================================================================================================/

	///Удаление строки из таблицы стрелкового вооружения
	void DeleteSmallArmsTableRow(int rowId);
	///Удаление строки из таблицы ДУБМ
	void DeleteRWSTableRow(int rowId);
	///Удаление строки из таблицы патрона
	void DeleteAmmoTableRow(int rowId);
	///Удаление строки из таблицы БПЛА
	void DeleteAircraftTableRow(int rowId);
	//====================================================================================================================================================================/
	
	///Возвращаем элементы таблицы
	std::vector<SmallArmsTableData> ReadSmallArmsTable();
	///Возвращаем элементы таблицы
	std::vector<AmmoTableData> ReadAmmoTable();
	///Возвращаем элементы таблицы
	std::vector<AircraftTableData> ReadAircraftTable();

	/*!\brief Получение значений выбранной строки из БД
	* 
	* \param [in] rowId id строки в БД
	* \param [out] smallArmsObject объект стрелкового вооружения
	*/
	void GetSmallArmsData(int rowId, SmallArms& smallArmsObject);

	/*!\brief Получение значений выбранной строки из БД
	*
	* \param [in] rowId id строки в БД
	* \param [out] rwsObject объект ДУБМ
	* \param [out] rwsRotationParameters объект параметров поворота
	*/
	void GetRWSData(int rowId, RWS& rwsObject, RWSRotationParameters& rwsRotationParameters);
	/*!\brief Получение значений выбранной строки из БД
	*
	* \param [in] rowId id строки в БД
	* \param [out] ammoObject объект патрона
	*/
	void GetAmmoData(int rowId, Ammo& ammoObject);
	/*!\brief Получение значений выбранной строки из БД
	*
	* \param [in] rowId id строки в БД
	* \param [out] uavObject объект БПЛА
	*/
	void GetUAVData(int rowId, UAV& uavObject);
	//====================================================================================================================================================================/

	//Редактирование строк в БД
	void EditSmallArmsTableRow(int rowId, std::string name, double rateOfFire);
	void EditRWSTableRow(int rowId, std::string name, double horizontalRotationSpeed, double verticalRotationSpeed);
	void EditAmmoTableRow(int rowId, std::string name, double caliber, double maxRange, double mass,
		double muzzleVelocity, Ammo ammo);
	void EditAircraftTableRow(int rowId, std::string name, double maxSpeed, double acceleration, double mass, double pitchingMoment, double yawMoment, double rollMoment, UAV uav);
	//====================================================================================================================================================================/

	
	~Database();

private:
	std::string smallArmsTable;
	std::string rwsTable;
	std::string ammoTable;
	std::string trajectoryTable;
	std::string aircraftTable;
	/// Перевод строки из одной кодировки в другую
	void ConvertCp1251ToUtf_8(std::string& sourceString, std::string& outputString);
	/// Перевод строки из одной кодировки в другую
	void ConvertUtf8ToCp1251(std::string& sourceString, std::string& outputString);

	sqlite3* db;
	void HandleDatabaseError(int databaseOperation, char* messageError);
	///Подключение, открытие и создание таблиц по необходимости базы данных
	void ConnectDatabase();
	
};

///Структуры данных для вывода информации
///Примечание, нельзя использовать для обработки информации в расчетных функциях
struct SmallArmsTableData {
	int id;
	std::string name;
	double rateOfFire;
};

///Структуры данных для вывода информации
///Примечание, нельзя использовать для обработки информации в расчетных функциях
struct AmmoTableData {
	int id;
	std::string name;
	double caliber;
	double maxRange;
	double mass;
	double muzzleVelocity;
	std::string dispersionEtaAndAngles;
};

///Структуры данных для вывода информации
///Примечание, нельзя использовать для обработки информации в расчетных функциях
struct AircraftTableData {
	int id;
	std::string name;
	double maxSpeed;
	double acceleration;
	double mass;
	double pitch;
	double roll;
	double yaw;
	std::string model3D;
};