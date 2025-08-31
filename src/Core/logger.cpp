#include "logger.h"
std::shared_ptr<spdlog::logger> Logger::getLoggerData()
{
    static std::shared_ptr<spdlog::logger> loggerData =
        spdlog::rotating_logger_mt("logger", "logs/Data.log", 50 * 1024 * 1024, 10);
    return loggerData;
}
std::shared_ptr<spdlog::logger> Logger::getLoggerImportantData()
{
    static std::shared_ptr<spdlog::logger> loggerImportantData =
        spdlog::rotating_logger_mt("loggerImportantData", "logs/ImportantData.log", 50 * 1024 * 1024, 10);
    return loggerImportantData;
}
void Logger::writeLog(const std::string& message, spdlog::level::level_enum level)
{
    auto logger = getLoggerData();
    spdlog::set_default_logger(logger);
    spdlog::set_level(spdlog::level::info);
    spdlog::set_pattern("[%d-%m-%Y %H:%M:%S.%e] [%n] [%^---%L---%$] %v");
    switch (level)
    {
    case spdlog::level::info:
        logger->info(message);
        break;
    case spdlog::level::debug:
        logger->debug(message);
        break;
    case spdlog::level::warn:
        logger->warn(message);
        break;
    case spdlog::level::err:
        logger->error(message);
        break;
    case spdlog::level::critical:
        logger->critical(message);
        break;
    default:
        logger->info(message);
        break;
    }
}

void Logger::writeLogData(const std::string& message, spdlog::level::level_enum level) {
    auto logger = getLoggerImportantData();
    spdlog::set_default_logger(logger);
    spdlog::set_level(spdlog::level::info);
    spdlog::set_pattern("[%d-%m-%Y %H:%M:%S.%e] [%n] [%^---%L---%$] %v");
    switch (level)
    {
    case spdlog::level::info:
        logger->info(message);
        break;
    case spdlog::level::debug:
        logger->debug(message);
        break;
    case spdlog::level::warn:
        logger->warn(message);
        break;
    case spdlog::level::err:
        logger->error(message);
        break;
    case spdlog::level::critical:
        logger->critical(message);
        break;
    default:
        logger->info(message);
        break;
    }
}
std::string Logger::pairToString(const std::pair<double, double>& p)
{
    std::stringstream ss;
    ss << "{ " << p.first << ", " << p.second << " }";
    return ss.str();
}

