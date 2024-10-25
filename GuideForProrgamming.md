 
 # Подключаем FetchContent для загрузки внешних библиотек
include(FetchContent)

# Модуль json для конфигурации
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

target_link_libraries(${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json)
    
    


[Чтение JSON конфигов ПРИМЕР]
    try {
        json ptz_settings;
        file >> ptz_settings;
        double speed_coef_x = ptz_settings["motion"]["speed_coef_x"].get<double>();
        double speed_coef_y = ptz_settings["motion"]["speed_coef_y"].get<double>();
        speed_x_f *= speed_coef_x;
        speed_y_f *= speed_coef_y;
    }
    catch (json::parse_error& e) {
        logger.error("Parsing error {}: {}", json_file_path, e.what());
        // return -1;
    }



std::string resources_folder = "resources";
std::string json_file_path = resources_folder + "/ptz_settings.json";
json_init(json_file_path);

// Проверка наличия папки resources
    if (!fs::exists(resources_folder)) {
        fs::create_directories(resources_folder);
    }




#Объявление экземпляра класса в самом начале
    Logger logger;

logger.info("Initializing PTZ...");
    try {
        udp_socket.open();
        logger.info("Opened UDP socket at {}:{}", ptz_ip, ptz_UDP_port);
    }
    catch (const std::exception& e) {
        logger.error("Failed to open UDP socket: {}", e.what());
    }
    if (!fs::exists(resources_folder)) {
        logger.warn("{} was not found, creating...", resources_folder);
        fs::create_directories(resources_folder);
    }
