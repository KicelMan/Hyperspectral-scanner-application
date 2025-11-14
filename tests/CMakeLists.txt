add_executable(hyperspectral_core_tests
    src/test_core_basic.cpp)

target_compile_features(hyperspectral_core_tests PUBLIC cxx_std_17)

target_link_libraries(hyperspectral_core_tests
    PRIVATE
        hyperspectral_core)

add_test(NAME core_basic_tests COMMAND hyperspectral_core_tests)
