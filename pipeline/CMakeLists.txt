add_library(hyperspectral_pipeline STATIC
    src/AcquisitionPipeline.cpp)

target_include_directories(hyperspectral_pipeline
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(hyperspectral_pipeline PUBLIC cxx_std_17)

target_link_libraries(hyperspectral_pipeline
    PUBLIC
        hyperspectral_core
        hyperspectral_devices)

if(ENABLE_OPENCV)
    target_include_directories(hyperspectral_pipeline
        PUBLIC
            ${OpenCV_INCLUDE_DIRS})

    target_link_libraries(hyperspectral_pipeline
        PUBLIC
            ${OpenCV_LIBS})
endif()
