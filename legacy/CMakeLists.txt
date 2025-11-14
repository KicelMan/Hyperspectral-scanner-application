cmake_minimum_required(VERSION 3.22)

project(MiniscannerApp  VERSION 1.0 DESCRIPTION "App for making hyperspectral images with Basler camera")

# Настройка стандарта C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Укажите путь к Qt ,Pylon и OpenCV 
set(OpenCV_DIR "C:/Users/TVlab1/Documents/libraries/opencv/build")
set(PYLON_ROOT "C:/Program Files/Basler/pylon 7/Development")
set(CMAKE_PREFIX_PATH "O:/programs/NewQt/6.8.0/msvc2022_64")

# Подключаем FetchContent для загрузки внешних библиотек
include(FetchContent)

# Модуль json для конфигурации
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

# Модуль spdlog для логирования
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.14.1
)
FetchContent_MakeAvailable(spdlog)



# Подключение Qt и OpenCV
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Charts SerialPort DataVisualization Concurrent )


find_package(OpenCV REQUIRED)

# Указание исходников и UI файлов (теперь mainwindow.ui находится в resources/)
set(SOURCES 
src/main.cpp 
src/mainwindow.cpp
src/configer.cpp  
src/CameraGUI.cpp
src/logger.cpp
src/ImageGrabber.cpp
src/ChannelConfig.cpp
src/SerialPortManager.cpp
src/ChannelTesterDialog.cpp

src/LEDController.cpp           # Добавлено
src/RawImageWriter.cpp          # Добавлено
src/HdrFileWriter.cpp   
src/DriftAnalyzer.cpp 
src/DriftWindow.cpp   


)
set(HEADERS 
include/mainwindow.h
include/configer.h
include/CameraGUI.h
include/logger.h
include/ImageGrabber.h
include/ChannelConfig.h
# include/HistogramData.h
include/SerialPortManager.h
include/LEDController.h
include/RawImageWriter.h
include/HdrFileWriter.h
include/DriftWindow.h
include/DriftAnalyzer.h
include/ChannelTesterDialog.h

        # Добавлено

)
set(UI_FILES resources/mainwindow.ui)

set(CONFIG_DIR ${CMAKE_SOURCE_DIR}/config)
# Путь для UI файлов и сгенерированных заголовков
set(UI_OUTPUT_DIR ${CMAKE_SOURCE_DIR}/include)

# Генерация ui_mainwindow.h из resources/mainwindow.ui в include/
qt6_wrap_ui(UI_HEADERS ${UI_FILES} OPTIONS -o ${UI_OUTPUT_DIR})
qt6_wrap_cpp(MOC_SOURCES ${HEADERS})  # Добавляем MOC обработку

# Создаём исполняемый файл
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UI_HEADERS} ${MOC_SOURCES})

# target_compile_definitions(${PROJECT_NAME} PRIVATE CONFIG_DIR=\"${CONFIG_DIR}\")

# Автоматическое перемещение ui_mainwindow.h в папку include/
add_custom_command(
    TARGET ${PROJECT_NAME}  POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rename 
        ${CMAKE_BINARY_DIR}/ui_mainwindow.h ${CMAKE_SOURCE_DIR}/include/ui_mainwindow.h
    COMMENT "Moving ui_mainwindow.h to include directory"
)


# Добавление включаемых директорий
target_include_directories(${PROJECT_NAME}  PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_BINARY_DIR}
    ${CMAKE_PREFIX_PATH}/include
    ${PYLON_ROOT}/include
)

target_link_directories(${PROJECT_NAME}  PRIVATE
${PYLON_ROOT}/lib/x64
)
# Линковка с Pylon, OpenCV и Qt
target_link_libraries(${PROJECT_NAME}  PRIVATE
    Qt6::Widgets
    Qt6::Charts
    Qt6::DataVisualization 
    Qt6::SerialPort
    Qt6::Core 
    Qt6::Gui
    Qt6::Concurrent
    ${OpenCV_LIBS}
    GCBase_MD_VC141_v3_1_Basler_pylon
    GenApi_MD_VC141_v3_1_Basler_pylon
    PylonBase_v7_4
    PylonC_v7_4
    PylonDataProcessing_v1_3
    PylonGUI_v7_4
    PylonUtility_v7_4
    nlohmann_json::nlohmann_json
    spdlog::spdlog

    )

message(STATUS "CMAKE_PREFIX_PATH = ${CMAKE_PREFIX_PATH}")

message(STATUS "Qt Include Path: ${CMAKE_PREFIX_PATH}/include")

# Экспорт команд для IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Установка исполняемого файла
install(TARGETS ${PROJECT_NAME}  DESTINATION bin)

