cmake_minimum_required(VERSION 3.22)

project(ProjectRunwayDataCenter
    VERSION 0.2.0
    DESCRIPTION "Mobile-first data center and technology business simulation"
    LANGUAGES C CXX
)

include(FetchContent)

option(RUNWAY_BUILD_TESTS "Build Project Runway unit tests" ON)
option(RUNWAY_FETCH_SDL "Fetch the pinned SDL3 dependency" ON)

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
    src/core/Uuid.cpp
    src/simulation/Simulation.cpp
)
target_include_directories(runway_engine PUBLIC include)
target_link_libraries(runway_engine PUBLIC runway_build_options)

add_library(runway_world
    src/physics/Aabb.cpp
    src/world/BuildGrid.cpp
    src/world/World.cpp
)
target_include_directories(runway_world PUBLIC include)
target_link_libraries(runway_world
    PUBLIC runway_engine runway_build_options
)

add_library(runway_persistence
    src/persistence/WorldSerializer.cpp
)
target_include_directories(runway_persistence PUBLIC include)
target_link_libraries(runway_persistence
    PUBLIC runway_world runway_build_options
)

add_library(runway_settings
    src/settings/Settings.cpp
)
target_include_directories(runway_settings PUBLIC include)
target_link_libraries(runway_settings PUBLIC runway_build_options)

add_library(runway_ui_state
    src/ui/MenuController.cpp
)
target_include_directories(runway_ui_state PUBLIC include)
target_link_libraries(runway_ui_state
    PUBLIC runway_settings runway_build_options
)

if(RUNWAY_FETCH_SDL)
    # Pin SDL3 instead of following the moving main branch.
    if(ANDROID)
        # SDLActivity loads libSDL3.so before libmain.so.
        set(SDL_SHARED ON CACHE BOOL "" FORCE)
        set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    else()
        set(SDL_SHARED OFF CACHE BOOL "" FORCE)
        set(SDL_STATIC ON CACHE BOOL "" FORCE)
    endif()
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SDL_INSTALL OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.4.22
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(SDL3)

    add_library(runway_presentation
        src/presentation/BitmapFont.cpp
        src/presentation/MenuRenderer.cpp
    )
    target_include_directories(runway_presentation PUBLIC include)
    target_link_libraries(runway_presentation
        PUBLIC
            SDL3::SDL3
            runway_ui_state
            runway_build_options
    )

    if(ANDROID)
        # SDLActivity.java loads this shared object as "main" and calls SDL_main.
        add_library(main SHARED
            src/app/main.cpp
        )
        set_target_properties(main PROPERTIES OUTPUT_NAME "main")
        target_link_libraries(main
            PRIVATE
                runway_engine
                runway_world
                runway_persistence
                runway_presentation
                SDL3::SDL3
        )
    else()
        add_executable(runway_sim
            src/app/main.cpp
        )
        target_link_libraries(runway_sim
            PRIVATE
                runway_engine
                runway_persistence
                runway_presentation
                SDL3::SDL3
        )
    endif()
else()
    message(STATUS "SDL3 fetch disabled: only portable core/settings tests will be built.")
endif()

if(RUNWAY_BUILD_TESTS)
    enable_testing()

    add_executable(runway_tests
        tests/unit/test_main.cpp
    )
    target_link_libraries(runway_tests
        PRIVATE
            runway_engine
            runway_settings
            runway_ui_state
            runway_persistence
            runway_build_options
    )
    add_test(NAME runway_unit_tests COMMAND runway_tests)
endif()
