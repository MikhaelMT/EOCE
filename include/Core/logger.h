#ifndef LOGGER_H
#define LOGGER_H

#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <string>
#include <sstream>

///Класс для написания логов
class Logger
{
public:
	/*!\brief Функция для записи данных в файл data.log
	* 
	* \param message Строка для записи в файл
	* \param level Уровень записи (см. документацию spdlog)
	*/
	static void writeLog(const std::string& message, spdlog::level::level_enum level);
	/*!\brief Функция для записи данных в файл importantData.log
	*
	* \param message Строка для записи в файл
	* \param level Уровень записи (см. документацию spdlog)
	*/
	static void writeLogData(const std::string& message, spdlog::level::level_enum level);
	static std::string pairToString(const std::pair<double, double>& p);
private:
//	static auto logger1 = spdlog::rotating_logger_mt("logger", "logs/Data.log", 5 * 1024 * 1024, 3);
	
	///\return logger spdlog::rotating_logger_mt("logger", "logs/Data.log", 50 * 1024 * 1024, 10);
	static std::shared_ptr<spdlog::logger> getLoggerData();
	///\return logger spdlog::rotating_logger_mt("loggerImportantData", "logs/ImportantData.log", 50 * 1024 * 1024, 10);
	static std::shared_ptr<spdlog::logger> getLoggerImportantData();
};

#endif // LOGGER_H
