# add_library(hyperspectral_devices STATIC
#     src/DummyCamera.cpp
#     src/DummyLedController.cpp)

# target_include_directories(hyperspectral_devices
#     PUBLIC
#         ${CMAKE_CURRENT_SOURCE_DIR}/include)

# target_compile_features(hyperspectral_devices PUBLIC cxx_std_17)

# target_link_libraries(hyperspectral_devices
#     PUBLIC
#         hyperspectral_core)
cmake_minimum_required(VERSION 3.16)

project(hyperspectral_devices)

find_package(OpenCV REQUIRED)

# Импортируем SDK PlayerOne
add_library(PlayerOneCamera SHARED IMPORTED)
set_target_properties(PlayerOneCamera PROPERTIES
    IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/lib/PlayerOneCamera.dll"
    IMPORTED_IMPLIB   "${CMAKE_SOURCE_DIR}/lib/PlayerOneCamera.lib"
)

add_library(hyperspectral_devices STATIC
    src/DummyCamera.cpp
    src/DummyLedController.cpp

    # PlayerOne
    src/PlayerOneCameraDevice.cpp

    include/hyperspectral/devices/ICamera.hpp
    include/hyperspectral/devices/ILedController.hpp
    include/hyperspectral/devices/DummyCamera.hpp
    include/hyperspectral/devices/DummyLedController.hpp
    include/hyperspectral/devices/PlayerOneCameraDevice.hpp
)

target_include_directories(hyperspectral_devices PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/lib
)

target_compile_features(hyperspectral_devices PUBLIC cxx_std_17)

target_link_libraries(hyperspectral_devices
    PUBLIC
        hyperspectral_core
        ${OpenCV_LIBS}
        PlayerOneCamera
)
