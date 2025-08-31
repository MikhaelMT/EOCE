#include "Database.h"
#include "logger.h"

#include <string>
#include <chrono>
#include <sstream>
#include "Windows.h"

#include "cereal/cereal.hpp"
#include <cereal/archives/json.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/map.hpp>

Database::Database() {
    ConnectDatabase();
}

void Database::InsertSmallArmsTable(std::string name, double rateOfFire)
{
	std::string insertion;
	char* messageError = 0;
	sqlite3_stmt* stmt;
	insertion = "INSERT INTO SmallArmsTable(NAME, RATE_OF_FIRE) VALUES(:NAME, :RATE_OF_FIRE);";
	int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
	if (databaseOperation != SQLITE_OK) {
		std::string errorMessage = sqlite3_errmsg(db);
		std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
	}
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
	sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
	sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":RATE_OF_FIRE"), rateOfFire);
	databaseOperation = sqlite3_step(stmt);
	if (databaseOperation != SQLITE_DONE) {
		std::string errorMessage = sqlite3_errmsg(db);
		std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
	}
	sqlite3_finalize(stmt);
    Logger::writeLogData("Data inserted into SmallArmsTable successfully.", spdlog::level::info);
}

void Database::InsertRWSTable(std::string name, double horizontalRotationSpeed, double verticalRotationSpeed){
    
    std::string insertion;
	char* messageError = 0;
	sqlite3_stmt* stmt;
	insertion = "INSERT INTO RWSTable(NAME, HORIZONTAL_ROTATION_SPEED, VERTICAL_ROTATION_SPEED) VALUES(:NAME, :HORIZONTAL_ROTATION_SPEED, :VERTICAL_ROTATION_SPEED);";
	int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
	if (databaseOperation != SQLITE_OK) {
		std::string errorMessage = sqlite3_errmsg(db);
		std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
	}
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
	sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
	sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":HORIZONTAL_ROTATION_SPEED"), horizontalRotationSpeed);
	sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":VERTICAL_ROTATION_SPEED"), verticalRotationSpeed);
	databaseOperation = sqlite3_step(stmt);
	if (databaseOperation != SQLITE_DONE) {
		std::string errorMessage = sqlite3_errmsg(db);
		std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
	sqlite3_finalize(stmt);
    Logger::writeLogData("Data inserted into RWSTable successfully.", spdlog::level::info);
}

void Database::InsertAmmoTable(std::string name, double caliber, double maxRange, double mass, double muzzleVelocity, 
    Ammo ammo)
{
    std::string insertion;
    char* messageError = 0;
    sqlite3_stmt* stmt;
    insertion = "INSERT INTO AmmoTable(NAME, CALIBER, MAX_RANGE, MASS, MUZZLE_VELOCITY, MEASURES_OF_DISPERSION_AND_ETA)" 
        "VALUES(:NAME, :CALIBER, :MAX_RANGE, :MASS, :MUZZLE_VELOCITY, :MEASURES_OF_DISPERSION_AND_ETA);";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);

    }
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
    sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":CALIBER"), caliber);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MAX_RANGE"), maxRange);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MASS"), mass);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MUZZLE_VELOCITY"), muzzleVelocity);
    
    //Сериализация и запись данных об отклонениях пули
    std::ostringstream measuresOfDispersionStream;
    std::string measuresOfDispersionString;
    {
        cereal::JSONOutputArchive archive(measuresOfDispersionStream);
        archive(ammo);
    }
    measuresOfDispersionString = measuresOfDispersionStream.str();
    sqlite3_bind_blob64(stmt, sqlite3_bind_parameter_index(stmt, ":MEASURES_OF_DISPERSION_AND_ETA"), measuresOfDispersionString.data(),
        measuresOfDispersionString.size(), SQLITE_STATIC);
    
    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);

    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Data inserted into AmmoTable successfully.", spdlog::level::info);

}

//Note: maybe need UAV replace
void Database::InsertAircraftTable(std::string name, double maxSpeed, double acceleration, double mass, double pitchingMoment, double yawMoment, double rollMoment, UAV uav)
{
    std::string insertion;
    char* messageError = 0;
    sqlite3_stmt* stmt;
    insertion = "INSERT INTO AircraftTable(NAME, MAX_SPEED, ACCELERATION, MASS, PITCHING_MOMENT, YAW_MOMENT, ROLL_MOMENT, _3D_MODEL)"
        "VALUES(:NAME, :MAX_SPEED, :ACCELERATION, :MASS, :PITCHING_MOMENT, :YAW_MOMENT, :ROLL_MOMENT, :_3D_MODEL);";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
    sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MAX_SPEED"), maxSpeed);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":ACCELERATION"), acceleration);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MASS"), mass);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":PITCHING_MOMENT"), pitchingMoment);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":YAW_MOMENT"), yawMoment);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":ROLL_MOMENT"), rollMoment);

    std::ostringstream _3DModelStream;
    {
        cereal::JSONOutputArchive archive(_3DModelStream);
        archive(uav);
    }
    std::string _3DStringStream = _3DModelStream.str();
    sqlite3_bind_blob64(stmt, sqlite3_bind_parameter_index(stmt, ":_3D_MODEL"), _3DStringStream.data(), _3DStringStream.size(), SQLITE_STATIC);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);

    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Data inserted into AircraftTable successfully.", spdlog::level::info);
}

void Database::DeleteSmallArmsTableRow(int rowId)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "DELETE FROM SmallArmsTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);

    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Delete SmallArmsTableRow successfully.", spdlog::level::info);
}

void Database::DeleteRWSTableRow(int rowId)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "DELETE FROM RWSTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Delete RWSTableRow successfully.", spdlog::level::info);
}

void Database::DeleteAmmoTableRow(int rowId)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "DELETE FROM AmmoTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);

    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Delete AmmoTableRow successfully.", spdlog::level::info);
}

void Database::DeleteAircraftTableRow(int rowId)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "DELETE FROM AircraftTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Delete AircraftTableRow successfully.", spdlog::level::info);
}

std::vector<SmallArmsTableData> Database::ReadSmallArmsTable()
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "SELECT * FROM SmallArmsTable;";
    std::vector<SmallArmsTableData> smallArmsTableData;

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    while ((databaseOperation = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve column values
        int id = sqlite3_column_int(stmt, 0);
        std::string name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        std::string cp1251String;
        ConvertUtf8ToCp1251(name, cp1251String);
        double rateOfFire = sqlite3_column_double(stmt, 2);
        smallArmsTableData.push_back({id, cp1251String, rateOfFire});
    }

    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Read SmallArmsTable successfully.", spdlog::level::info);

    return smallArmsTableData;
}

std::vector<AmmoTableData> Database::ReadAmmoTable()
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "SELECT * FROM AmmoTable;";
    std::vector<AmmoTableData> ammoTableData;

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    while ((databaseOperation = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve column values
        int id = sqlite3_column_int(stmt, 0);
        std::string name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        std::string nameCp1251String;
        ConvertUtf8ToCp1251(name, nameCp1251String);
        double caliber = sqlite3_column_double(stmt, 2);
        double maxRange = sqlite3_column_double(stmt, 3);
        double mass = sqlite3_column_double(stmt, 4);
        double muzzleVelocity = sqlite3_column_double(stmt, 5);
        std::string dispersionAndEta= std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)));
        std::string dEtaCp1251String;
        ConvertUtf8ToCp1251(dispersionAndEta, dEtaCp1251String);
        ammoTableData.push_back({ id, nameCp1251String, caliber, maxRange, mass, muzzleVelocity, dispersionAndEta });
    }

    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Read AmmoTable successfully.", spdlog::level::info);
    return ammoTableData;
}

std::vector<AircraftTableData> Database::ReadAircraftTable()
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "SELECT * FROM AircraftTable;";
    std::vector<AircraftTableData> aircraftTableData;

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    while ((databaseOperation = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve column values
        int id = sqlite3_column_int(stmt, 0);
        std::string name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        std::string nameCp1251String;
        ConvertUtf8ToCp1251(name, nameCp1251String);
        double maxSpeed = sqlite3_column_double(stmt, 2);
        double acceleration = sqlite3_column_double(stmt, 3);
        double mass = sqlite3_column_double(stmt, 4);
        double pitchingMoment = sqlite3_column_double(stmt, 5);
        double yawMoment = sqlite3_column_double(stmt, 6);
        double rollMoment = sqlite3_column_double(stmt, 7);
        std::string model3D = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
        std::string model3DCp1251String;
        ConvertUtf8ToCp1251(model3D, model3DCp1251String);
        aircraftTableData.push_back({ id, nameCp1251String, maxSpeed, acceleration, mass, pitchingMoment, rollMoment, yawMoment, model3DCp1251String });
    }

    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Read AircraftTable successfully.", spdlog::level::info);
    return aircraftTableData;
}

void Database::GetSmallArmsData(int rowId, SmallArms& smallArmsObject)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "SELECT * FROM SmallArmsTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    while ((databaseOperation = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve column values
        int id = sqlite3_column_int(stmt, 0);
        std::string name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        std::string cp1251String;
        ConvertUtf8ToCp1251(name, cp1251String);
        double rateOfFire = sqlite3_column_double(stmt, 2);
        smallArmsObject.SetId(id);
        smallArmsObject.SetName(cp1251String);
        smallArmsObject.SetRateOfFire(rateOfFire);
    }

    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);

}

void Database::GetRWSData(int rowId, RWS& rwsObject, RWSRotationParameters& rwsRotationParameters)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "SELECT * FROM RWSTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    while ((databaseOperation = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve column values
        int id = sqlite3_column_int(stmt, 0);
        std::string name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        std::string cp1251String;
        ConvertUtf8ToCp1251(name, cp1251String);
        double horizontalRotationSpeed = sqlite3_column_double(stmt, 2);
        double elevationRotationSpeed = sqlite3_column_double(stmt, 3);
        rwsObject.SetId(id);
        rwsObject.SetName(cp1251String);
        rwsObject.SetName(name);
        rwsRotationParameters.SetTurretHorizontalRotationSpeed(horizontalRotationSpeed);
        rwsRotationParameters.SetTurretElevationRotationSpeed(elevationRotationSpeed);
    }

    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
}

void Database::GetAmmoData(int rowId, Ammo& ammoObject)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "SELECT * FROM AmmoTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    while ((databaseOperation = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve column values
        int id = sqlite3_column_int(stmt, 0);
        std::string name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        std::string cp1251String;
        ConvertUtf8ToCp1251(name, cp1251String);
        double caliber = sqlite3_column_double(stmt, 2);
        double maxRange = sqlite3_column_double(stmt, 3);
        double mass = sqlite3_column_double(stmt, 4);
        double muzzleVelocity = sqlite3_column_double(stmt, 5);

        //Получение данных об отклонениях пули из базы данных и запись в переменные объекта
        const void* measuresOfDispersionData = sqlite3_column_blob(stmt, 6);
        int blobDataSize = sqlite3_column_bytes(stmt, 6);
        std::stringstream measuresOfDispersionStream;
        measuresOfDispersionStream.write((const char*)measuresOfDispersionData, blobDataSize);
        
        //Write data to measuresOfDispersion
        {
            cereal::JSONInputArchive archive(measuresOfDispersionStream);
            archive(ammoObject);
        }

        ammoObject.SetId(id);
        ammoObject.SetName(cp1251String);
        ammoObject.SetCaliber(caliber);
        ammoObject.SetMaxRange(maxRange);
        ammoObject.SetMass(mass);
        ammoObject.SetMuzzleVelocity(muzzleVelocity);

    }

    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);

}

void Database::GetUAVData(int rowId, UAV& uavObject)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "SELECT * FROM AircraftTable WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        throw std::runtime_error(preparingStatement + errorMessage);
    }

    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);

    while ((databaseOperation = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve column values
        int id = sqlite3_column_int(stmt, 0);
        std::string name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        std::string cp1251String;
        ConvertUtf8ToCp1251(name, cp1251String);
        double maxSpeed = sqlite3_column_double(stmt, 2);
        double acceleration = sqlite3_column_double(stmt, 3);
        double mass = sqlite3_column_double(stmt, 4);
        double pitchingMoment = sqlite3_column_double(stmt, 5);
        double yawMoment = sqlite3_column_double(stmt, 6);
        double rollMoment = sqlite3_column_double(stmt, 7);

        const void* _3DModelBlob = sqlite3_column_blob(stmt, 8);
        int blobDataSize = sqlite3_column_bytes(stmt, 8);
        std::stringstream _3DModelStream;
        _3DModelStream.write((const char*)_3DModelBlob, blobDataSize);
        std::string adsf = _3DModelStream.str();

        //Write data to uavLocalObjectGeometryProperties
        {
            cereal::JSONInputArchive archive(_3DModelStream);
            archive(uavObject);
        }

        //NAME, MAX_SPEED, ACCELERATION, MASS, PITCHING_MOMENT, YAW_MOMENT, ROLL_MOMENT, _3D_MODEL

        uavObject.SetId(id);
        uavObject.SetName(cp1251String);
        uavObject.SetMaxSpeed(maxSpeed);
        uavObject.SetAcceleration(acceleration);
        uavObject.SetMass(mass);
        uavObject.SetPitchingMoment(pitchingMoment);
        uavObject.SetYawMoment(yawMoment);
        uavObject.SetRollMoment(rollMoment);

    }

    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
}

void Database::EditSmallArmsTableRow(int rowId, std::string name, double rateOfFire)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "UPDATE SmallArmsTable SET NAME = :NAME, RATE_OF_FIRE = :RATE_OF_FIRE WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);
    sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":RATE_OF_FIRE"), rateOfFire);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Edit SmallArmsTableRow successfully.", spdlog::level::info);
}

void Database::EditRWSTableRow(int rowId, std::string name, double horizontalRotationSpeed, double verticalRotationSpeed)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "UPDATE RWSTable SET NAME = :NAME, HORIZONTAL_ROTATION_SPEED = :HORIZONTAL_ROTATION_SPEED, VERTICAL_ROTATION_SPEED = :VERTICAL_ROTATION_SPEED WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);
    sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":HORIZONTAL_ROTATION_SPEED"), horizontalRotationSpeed);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":VERTICAL_ROTATION_SPEED"), verticalRotationSpeed);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Edit RWSTableRow successfully.", spdlog::level::info);

}

void Database::EditAmmoTableRow(int rowId, std::string name, double caliber, double maxRange, double mass, double muzzleVelocity, Ammo ammo)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "UPDATE AmmoTable SET NAME = :NAME, CALIBER = :CALIBER, MAX_RANGE = :MAX_RANGE, MASS = :MASS, "
        "MUZZLE_VELOCITY = :MUZZLE_VELOCITY, MEASURES_OF_DISPERSION = :MEASURES_OF_DISPERSION  WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);
    sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":CALIBER"), caliber);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MAX_RANGE"), maxRange);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MASS"), mass);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MUZZLE_VELOCITY"), muzzleVelocity);

    std::ostringstream measuresOfDispersionStream;
    std::string measuresOfDispersionString;
    {
        cereal::JSONOutputArchive archive(measuresOfDispersionStream);
        archive(ammo);
    }
    measuresOfDispersionString = measuresOfDispersionStream.str();
    sqlite3_bind_blob64(stmt, sqlite3_bind_parameter_index(stmt, ":MEASURES_OF_DISPERSION"), measuresOfDispersionString.data(),
        measuresOfDispersionString.size(), SQLITE_STATIC);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Edit AmmoTableRow successfully.", spdlog::level::info);

}

void Database::EditAircraftTableRow(int rowId, std::string name, double maxSpeed, double acceleration, double mass, double pitchingMoment, double yawMoment, double rollMoment, UAV uav)
{
    std::string insertion;
    sqlite3_stmt* stmt;
    insertion = "UPDATE AircraftTable SET NAME = :NAME, MAX_SPEED = :MAX_SPEED, ACCELERATION = :ACCELERATION, MASS = :MASS, "
        "PITCHING_MOMENT = :PITCHING_MOMENT, YAW_MOMENT = :YAW_MOMENT, ROLL_MOMENT = :ROLL_MOMENT, _3D_MODEL = :_3D_MODEL WHERE ID = :ID;";

    int databaseOperation = sqlite3_prepare_v2(db, insertion.c_str(), -1, &stmt, nullptr);
    if (databaseOperation != SQLITE_OK) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string preparingStatement = "Failed prepare statement SMT: ";
        Logger::writeLogData(preparingStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(preparingStatement + errorMessage);
    }
    std::string utf_8Name;
    ConvertCp1251ToUtf_8(name, utf_8Name);
    sqlite3_bind_int(stmt, sqlite3_bind_parameter_index(stmt, ":ID"), rowId);
    sqlite3_bind_text(stmt, sqlite3_bind_parameter_index(stmt, ":NAME"), utf_8Name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MAX_SPEED"), maxSpeed);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":ACCELERATION"), acceleration);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":MASS"), mass);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":PITCHING_MOMENT"), pitchingMoment);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":YAW_MOMENT"), yawMoment);
    sqlite3_bind_double(stmt, sqlite3_bind_parameter_index(stmt, ":ROLL_MOMENT"), rollMoment);

    std::ostringstream _3DModelStream;
    std::string _3DModelString;
    {
        cereal::JSONOutputArchive archive(_3DModelStream);
        archive(uav);
    }
    _3DModelString = _3DModelStream.str();
    sqlite3_bind_blob64(stmt, sqlite3_bind_parameter_index(stmt, ":_3D_MODEL"), _3DModelString.data(),
        _3DModelString.size(), SQLITE_STATIC);

    databaseOperation = sqlite3_step(stmt);
    if (databaseOperation != SQLITE_DONE) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string executionStatement = "Execution failed SMT: ";
        Logger::writeLogData(executionStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(executionStatement + errorMessage);
    }
    sqlite3_finalize(stmt);
    Logger::writeLogData("Edit AircraftTableRow successfully.", spdlog::level::info);

}

Database::~Database()
{

    sqlite3_close(db);

}

void Database::ConvertCp1251ToUtf_8(std::string& sourceString, std::string& outputString)
{
    int size = MultiByteToWideChar(CP_ACP, MB_COMPOSITE, sourceString.c_str(),
        sourceString.length(), nullptr, 0);
    std::wstring utf16_str(size, '\0');
    MultiByteToWideChar(CP_ACP, MB_COMPOSITE, sourceString.c_str(),
        sourceString.length(), &utf16_str[0], size);

    int utf8_size = WideCharToMultiByte(CP_UTF8, 0, utf16_str.c_str(),
        utf16_str.length(), nullptr, 0,
        nullptr, nullptr);
    std::string utf8_str(utf8_size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, utf16_str.c_str(),
        utf16_str.length(), &utf8_str[0], utf8_size,
        nullptr, nullptr);
    outputString = utf8_str;
}

void Database::ConvertUtf8ToCp1251(std::string& sourceString, std::string& outputString)
{
    int size = MultiByteToWideChar(CP_UTF8, 0, sourceString.c_str(),
        sourceString.length(), nullptr, 0);
    std::wstring utf16_str(size, '\0');
    MultiByteToWideChar(CP_UTF8, 0, sourceString.c_str(),
        sourceString.length(), &utf16_str[0], size);


    int cp1251_size = WideCharToMultiByte(CP_ACP, 0, utf16_str.c_str(),
        utf16_str.length(), nullptr, 0,
        nullptr, nullptr);
    std::string cp1251_str(cp1251_size, '\0');

    WideCharToMultiByte(CP_ACP, 0, utf16_str.c_str(),
        utf16_str.length(), &cp1251_str[0], cp1251_size,
        nullptr, nullptr);
    outputString = cp1251_str;

}

void Database::HandleDatabaseError(int databaseOperation, char* messageError)
{
    if (databaseOperation != SQLITE_OK) {
        std::string SQLStatement = "SQLiteError ";
        throw std::runtime_error(SQLStatement + messageError);
        sqlite3_free(messageError);

        //Old version
        //std::cerr << "SQLite Error -" << messageError << std::endl;
        //sqlite3_free(messageError);
    }
}

void Database::ConnectDatabase()
{
    int databaseOperation = sqlite3_open("test.db", &db);
    if (databaseOperation) {
        std::string errorMessage = sqlite3_errmsg(db);
        std::string openDBStatement = "Error open DB: ";
        Logger::writeLogData(openDBStatement + errorMessage, spdlog::level::err);
        throw std::runtime_error(openDBStatement + errorMessage);
    }

    smallArmsTable = "CREATE TABLE IF NOT EXISTS SmallArmsTable("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, "
        "NAME TEXT NOT NULL, "
        "RATE_OF_FIRE DOUBLE);";

    //Таблица для дистанционного управляемого модуля
    rwsTable = "CREATE TABLE IF NOT EXISTS RWSTable("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, "
        "NAME TEXT NOT NULL, "
        "HORIZONTAL_ROTATION_SPEED DOUBLE, "
        "VERTICAL_ROTATION_SPEED DOUBLE);";


    ammoTable = "CREATE TABLE IF NOT EXISTS AmmoTable("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, "
        "NAME TEXT NOT NULL, "
        "CALIBER DOUBLE, "
        "MAX_RANGE DOUBLE, "
        "MASS DOUBLE, "
        "MUZZLE_VELOCITY DOUBLE, "
        "MEASURES_OF_DISPERSION_AND_ETA BLOB);";

   trajectoryTable = "CREATE TABLE IF NOT EXISTS TrajectoryTable("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, "
        "AMMO_ID INTEGER NOT NULL, "
        "TRAJECTORY_PARAMETERS BLOB, "
        "FOREIGN KEY (AMMO_ID) REFERENCES AmmoTable (ID));";

    aircraftTable = "CREATE TABLE IF NOT EXISTS AircraftTable("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, "
        "NAME TEXT NOT NULL, "
        "MAX_SPEED DOUBLE, "
        "ACCELERATION DOUBLE, "
        "MASS DOUBLE, "
        //Момент тяги
        "PITCHING_MOMENT DOUBLE, "
        //Момент рыскания
        "YAW_MOMENT DOUBLE, "
        //Момент крена
        "ROLL_MOMENT DOUBLE, "
        "_3D_MODEL BLOB);";

    char* messageError;
    databaseOperation = sqlite3_exec(db, smallArmsTable.c_str(), NULL, 0, &messageError);
    HandleDatabaseError(databaseOperation, messageError);

    databaseOperation = sqlite3_exec(db, rwsTable.c_str(), NULL, 0, &messageError);
    HandleDatabaseError(databaseOperation, messageError); 
    
    databaseOperation = sqlite3_exec(db, ammoTable.c_str(), NULL, 0, &messageError);
    HandleDatabaseError(databaseOperation, messageError);
    
    databaseOperation = sqlite3_exec(db, trajectoryTable.c_str(), NULL, 0, &messageError);
    HandleDatabaseError(databaseOperation, messageError);

    databaseOperation = sqlite3_exec(db, aircraftTable.c_str(), NULL, 0, &messageError);
    HandleDatabaseError(databaseOperation, messageError);
    Logger::writeLogData("Connect Database successfully.", spdlog::level::info);

}
