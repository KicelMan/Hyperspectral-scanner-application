#include "logger.h"
#include <iostream>
#include <filesystem>

void setupLogger() {
   try {
        // Проверяем и создаем папку для логов
        if (!std::filesystem::exists("logs")) {
            std::filesystem::create_directory("logs");
        }

        try {
            // файл не будет обнуляться, а время будет добавляться к каждой записи
        // Создаем sink для вывода в консоль с цветами
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        console_sink->set_level(spdlog::level::info);  // Уровень для консоли - info
        // console_sink->set_pattern("[%^%l%$] %v");      // Устанавливаем формат лога
        console_sink->set_pattern("[%d.%m.%Y %H:%M:%S.%e] [%^%l%$] %v");

        // Создаем sink для вывода в файл
        auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/app.log", true);
        file_sink->set_level(spdlog::level::trace);    // Уровень для файла - trace (записывает все)
        console_sink->set_pattern("[%d.%m.%Y %H:%M:%S.%e] [%^%l%$] %v");

        // Объединяем оба sink'а в один логгер
        std::vector<spdlog::sink_ptr> sinks{console_sink, file_sink};
        auto logger = std::make_shared<spdlog::logger>("multi_sink", sinks.begin(), sinks.end());

        // Устанавливаем глобальный логгер и уровень логирования
        spdlog::set_default_logger(logger);
        spdlog::set_level(spdlog::level::trace);  // Глобальный уровень логирования
        spdlog::flush_on(spdlog::level::info);    // Автоматически сбрасывать логи уровня info и выше

        // logger->set_pattern("%v");
        auto print_dashes = [](int count) {
        return std::string(count, '-');
        };
        int num_dashes = 500;
        logger->info(print_dashes(num_dashes));




        spdlog::info("Logger initialized. Logging to console and 'logs/app.log'.");
    } catch (const spdlog::spdlog_ex& ex) {
        std::cerr << "Log initialization failed: " << ex.what() << std::endl;
    }
    } catch (const std::exception& e) {
        std::cerr << "Failed to create log directory: " << e.what() << std::endl;
    }
}


