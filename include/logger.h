#ifndef LOGGER_H
#define LOGGER_H


#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>  // Для вывода в консоль с цветами
#include <spdlog/sinks/basic_file_sink.h>     // Для вывода в файл

void setupLogger();

#endif
