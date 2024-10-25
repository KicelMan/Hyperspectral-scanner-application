// configer.cpp
#include "configer.h"

void json_init(const std::string& json_path) {
    if (!fs::exists(json_path)) {
        // spdlog::warn("The {} was not found, creating with default parameters...", json_path);
        // spdlog::warn("The {} was not found, creating with default parameters...", json_path);
        // create_default_json(json_path);

        // Создание JSON с дефолтными параметрами
        json default_json = {
            {"camera_type","Basler daA1920-160uc"}
        };

        // Запись JSON в файл
        std::ofstream file(json_path);
        if (file.is_open()) {
            file << default_json.dump(4); // Запись с форматированием
            file.close();
        }
    }
}