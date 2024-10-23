cmake_minimum_required(VERSION 3.22)

project(MiniscannerApp VERSION 1.0 DESCRIPTION "App for making hyperspectral images with Basler camera")

# Настройка стандарта C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Укажите путь к Qt ,Pylon и OpenCV 
set(OpenCV_DIR "C:/Users/TVlab1/Documents/libraries/opencv/build")
set(PYLON_ROOT "C:/Program Files/Basler/pylon 7/Development")

# include_directories(${PYLON_ROOT}/include)
# link_directories(${PYLON_ROOT}/lib/x64)

# Подключение Qt и OpenCV
set(CMAKE_PREFIX_PATH "O:/programs/NewQt/6.8.0/msvc2022_64")
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

# Указание исходников и UI файлов (теперь mainwindow.ui находится в resourses/)
set(SOURCES src/main.cpp src/mainwindow.cpp)
set(HEADERS include/mainwindow.h)

# Путь для UI файлов и сгенерированных заголовков
set(UI_OUTPUT_DIR ${CMAKE_SOURCE_DIR}/include)

# Генерация ui_mainwindow.h из resourses/mainwindow.ui в include/
qt6_wrap_ui(UI_HEADERS resourses/mainwindow.ui OPTIONS -o ${UI_OUTPUT_DIR})
qt6_wrap_cpp(MOC_SOURCES ${HEADERS})  # Добавляем MOC обработку

# Создаём исполняемый файл
add_executable(MiniscannerApp ${SOURCES} ${HEADERS} ${UI_HEADERS} ${MOC_SOURCES})

# Линковка с Pylon, OpenCV и Qt
target_link_libraries(MiniscannerApp PRIVATE
    Qt6::Widgets
    ${OpenCV_LIBS}
    # PylonBase_v7_4
  
    )


# Автоматическое перемещение ui_mainwindow.h в папку include/
add_custom_command(
    TARGET MiniscannerApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rename 
        ${CMAKE_BINARY_DIR}/ui_mainwindow.h ${CMAKE_SOURCE_DIR}/include/ui_mainwindow.h
    COMMENT "Moving ui_mainwindow.h to include directory"
)


# Добавление включаемых директорий
target_include_directories(MiniscannerApp PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_BINARY_DIR}
    ${CMAKE_PREFIX_PATH}/include
    ${PYLON_ROOT}/include
    ${PYLON_ROOT}/lib/x64
)

message(STATUS "CMAKE_PREFIX_PATH = ${CMAKE_PREFIX_PATH}")

message(STATUS "Qt Include Path: ${CMAKE_PREFIX_PATH}/include")

# Экспорт команд для IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Установка исполняемого файла
install(TARGETS MiniscannerApp DESTINATION bin)
cmake_minimum_required(VERSION 3.22)

