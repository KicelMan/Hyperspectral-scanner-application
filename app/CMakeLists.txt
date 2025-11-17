# add_executable(hyperspectral_app
#     src/main.cpp)

# target_compile_features(hyperspectral_app PUBLIC cxx_std_17)

# target_link_libraries(hyperspectral_app
#     PRIVATE
#         hyperspectral_ui
#         hyperspectral_pipeline
#         hyperspectral_devices
#         hyperspectral_core
#         Qt6::Widgets)


add_executable(hyperspectral_app
    src/main.cpp
)

target_compile_features(hyperspectral_app PUBLIC cxx_std_17)

target_link_libraries(hyperspectral_app
    PRIVATE
        hyperspectral_ui
        hyperspectral_pipeline
        hyperspectral_devices
        hyperspectral_core
        Qt6::Widgets
)
