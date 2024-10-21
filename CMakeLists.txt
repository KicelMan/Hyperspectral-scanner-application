cmake_minimum_required(VERSION 3.22)  # Версия CMake, поддерживающая C++23

project(MiniscannerApp VERSION 1.0 DESCRIPTION "App for making hyperspecltral images with Basler camera")

# Настройка стандарта C++
set(CMAKE_CXX_STANDARD 23)  # Указываем стандарт C++23
set(CMAKE_CXX_STANDARD_REQUIRED ON)  # Обязательно используем C++23
set(CMAKE_CXX_EXTENSIONS OFF)  # Отключаем нестандартные расширения компилятора

# Укажите путь к Qt и OpenCV (если требуется)
set(CMAKE_PREFIX_PATH "O:/programs/NewQt/6.8.0/msvc2022_64")
set(OpenCV_DIR "C:/Users/TVlab1/Documents/libraries/opencv/build")

# Подключение Qt и OpenCV
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

# Указание исходников и UI файлов
set(SOURCES src/main.cpp src/mainwindow.cpp)
set(HEADERS include/mainwindow.h)
qt_wrap_ui(UI_HEADERS src/mainwindow.ui)  # Генерируем файлы для UI из Qt Designer

# Создание исполняемого файла
add_executable(MyApp ${SOURCES} ${HEADERS} ${UI_HEADERS})

# Линковка с Qt и OpenCV
target_link_libraries(MyApp PRIVATE Qt6::Widgets ${OpenCV_LIBS})

# Добавление включаемых директорий (если используются заголовочные файлы)
target_include_directories(MyApp PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Установка исполняемого файла
install(TARGETS MyApp DESTINATION bin)