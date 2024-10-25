// logger.hpp
#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <string>

class Logger {
public:
    // Logger(std::string& log_path);
    Logger();
    ~Logger();

    // Наследование методов
    template<typename... Args>
    void info(const char* fmt, const Args&... args) {
        logger->info(fmt, args...);
    }

    template<typename... Args>
    void debug(const char* fmt, const Args&... args) {
        logger->debug(fmt, args...);
    }

    template<typename... Args>
    void warn(const char* fmt, const Args&... args) {
        logger->warn(fmt, args...);
    }

    template<typename... Args>
    void error(const char* fmt, const Args&... args) {
        logger->error(fmt, args...);
    }

    template<typename... Args>
    void critical(const char* fmt, const Args&... args) {
        logger->critical(fmt, args...);
    }

private:
    std::shared_ptr<spdlog::logger> logger;
};

#endif // LOGGER_HPP