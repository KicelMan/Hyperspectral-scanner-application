add_library(hyperspectral_ui STATIC
    src/MainWindow.cpp)

target_include_directories(hyperspectral_ui
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(hyperspectral_ui PUBLIC cxx_std_17)

target_link_libraries(hyperspectral_ui
    PUBLIC
        hyperspectral_pipeline
        Qt6::Widgets)
