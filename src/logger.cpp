// logger.cpp
#include "logger.h"

/**
 * Constructor for Logger class.
 * If logger with name "multi_sink" does not exist, it creates new one with two sinks:
 * stdout_color_sink_mt and basic_file_sink_mt with name "logs/app.log".
 * Then it prints a separating line with dashes, and sets pattern for logging messages.
 * Pattern is: "%d.%m.%Y %H:%M:%S.%e] [%^%l%$] %v"
 */
Logger::Logger() {
    // init();
    logger = spdlog::get("multi_sink");
    if (!logger) {
        logger = spdlog::create<spdlog::sinks::stdout_color_sink_mt>("multi_sink");
        logger->sinks().push_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/app.log", false));
    }

    logger->set_pattern("%v");
    auto print_dashes = [](int count) {
        return std::string(count, '-');
    };
    int num_dashes = 500;
    logger->info(print_dashes(num_dashes));

    logger->set_pattern("[%d.%m.%Y %H:%M:%S.%e] [%^%l%$] %v");
}

/**
 * Destructor for Logger class.
 * Shutdowns spdlog.
 */
Logger::~Logger() {
    spdlog::shutdown();
}