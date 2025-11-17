# add_library(hyperspectral_ui STATIC
#     src/MainWindow.cpp)

# target_include_directories(hyperspectral_ui
#     PUBLIC
#         ${CMAKE_CURRENT_SOURCE_DIR}/include)

# target_link_libraries(ui PUBLIC devices)


# target_compile_features(hyperspectral_ui PUBLIC cxx_std_17)

# target_link_libraries(hyperspectral_ui
#     PUBLIC
#         hyperspectral_pipeline
#         Qt6::Widgets)
add_library(hyperspectral_ui STATIC
    src/MainWindow.cpp
    src/PlayerOneQtWorker.cpp
    include/hyperspectral/ui/MainWindow.hpp
    include/hyperspectral/ui/PlayerOneQtWorker.hpp
)

target_include_directories(hyperspectral_ui
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(hyperspectral_ui
    PUBLIC
        hyperspectral_pipeline
        hyperspectral_devices
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

target_compile_features(hyperspectral_ui PUBLIC cxx_std_17)
