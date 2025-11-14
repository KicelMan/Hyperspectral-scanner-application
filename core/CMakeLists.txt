add_library(hyperspectral_core STATIC
    src/HyperCube.cpp)

target_include_directories(hyperspectral_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(hyperspectral_core PUBLIC cxx_std_17)
