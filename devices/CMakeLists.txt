add_library(hyperspectral_devices STATIC
    src/DummyCamera.cpp
    src/DummyLedController.cpp)

target_include_directories(hyperspectral_devices
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(hyperspectral_devices PUBLIC cxx_std_17)

target_link_libraries(hyperspectral_devices
    PUBLIC
        hyperspectral_core)
