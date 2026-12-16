cmake_minimum_required(VERSION 3.22)

project(ProjectRunwayDataCenter
    VERSION 0.1.0
    DESCRIPTION "Mobile-first data center and technology business simulation"
    LANGUAGES CXX
)

option(RUNWAY_BUILD_TESTS "Build Project Runway unit tests" ON)

add_library(runway_build_options INTERFACE)
target_compile_features(runway_build_options INTERFACE cxx_std_20)

if(MSVC)
    target_compile_options(runway_build_options INTERFACE /W4 /permissive-)
else()
    target_compile_options(runway_build_options INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
    )
endif()

add_library(runway_engine
    src/core/SimulationClock.cpp
    src/simulation/Simulation.cpp
)

target_include_directories(runway_engine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(runway_engine PUBLIC runway_build_options)

add_executable(runway_sim
    src/app/main.cpp
)
target_link_libraries(runway_sim PRIVATE runway_engine)

if(RUNWAY_BUILD_TESTS)
    enable_testing()

    add_executable(runway_tests
        tests/unit/test_main.cpp
    )
    target_link_libraries(runway_tests PRIVATE runway_engine)
    add_test(NAME runway_unit_tests COMMAND runway_tests)
endif()
