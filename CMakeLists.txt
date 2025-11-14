cmake_minimum_required(VERSION 3.16)

project(HyperspectralScanner
    VERSION 0.1.0
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_QT "Build Qt UI and GUI application" ON)
option(ENABLE_OPENCV "Enable OpenCV-based processing" OFF)

if(ENABLE_QT)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)
    find_package(Qt6 6.2 COMPONENTS Widgets REQUIRED)
endif()

if(ENABLE_OPENCV)
    find_package(OpenCV 4.5 REQUIRED COMPONENTS core imgproc)
    add_compile_definitions(HYPER_HAS_OPENCV=1)
endif()

enable_testing()

add_subdirectory(core)
add_subdirectory(devices)
add_subdirectory(pipeline)

if(ENABLE_QT)
    add_subdirectory(ui)
    add_subdirectory(app)
endif()

add_subdirectory(tests)
