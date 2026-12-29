cmake_minimum_required(VERSION 3.16)
project(tamagotchi VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TAMA_BUILD_TESTS "Build unit tests" ON)
option(TAMA_BUILD_SDL "Build the SDL3 frontend" ON)

# Default to Release if nothing was chosen
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Shared warning flags
add_library(tama_warnings INTERFACE)
if(MSVC)
  target_compile_options(tama_warnings INTERFACE /W4)
else()
  target_compile_options(tama_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Copy assets folder to build directory
file(COPY ${CMAKE_SOURCE_DIR}/src/assets
    DESTINATION ${CMAKE_BINARY_DIR})

# ---------------------------------------------------------------------------
# Core: pure game logic, no platform dependencies (portable to embedded)
# ---------------------------------------------------------------------------
add_library(tama_core
  src/core/pet.cpp
  src/core/needs.cpp
  src/core/pet_state_machine.cpp
  src/core/game.cpp
  src/core/minigames.cpp
)
target_include_directories(tama_core PUBLIC src)
target_link_libraries(tama_core PRIVATE tama_warnings)

# ---------------------------------------------------------------------------
# Platform: concrete implementations of the interfaces in src/platform
# ---------------------------------------------------------------------------
add_library(tama_platform
  src/platform/clock.cpp
  src/platform/storage.cpp
  src/platform/terminal_input.cpp
  src/platform/command_manager.cpp
)
target_link_libraries(tama_platform PUBLIC tama_core PRIVATE tama_warnings)

# ---------------------------------------------------------------------------
# Terminal app (default frontend)
# ---------------------------------------------------------------------------
add_executable(tama_cli src/app/main_cli.cpp)
target_link_libraries(tama_cli PRIVATE tama_platform tama_warnings)

# ---------------------------------------------------------------------------
# Optional SDL3 frontend (sprites, sound, window)
# ---------------------------------------------------------------------------
if(TAMA_BUILD_SDL)

    find_package(SDL3 REQUIRED CONFIG)
    find_package(SDL3_ttf REQUIRED CONFIG)

    add_library(tama_sdl
        src/platform/sdl/sdl_renderer.cpp
        src/platform/sdl/sdl_input.cpp
    )

    target_link_libraries(tama_sdl
        PUBLIC
            tama_platform
            SDL3::SDL3
            SDL3_ttf::SDL3_ttf
        PRIVATE
            tama_warnings
    )

    add_executable(tama_sdl_app src/app/main_sdl.cpp)
    set_target_properties(tama_sdl_app PROPERTIES WIN32_EXECUTABLE FALSE)

    # Force Windows console subsystem
    if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_link_options(tama_sdl_app PRIVATE "-Wl,-subsystem,console")
    endif()

    target_link_libraries(tama_sdl_app
        PRIVATE
            tama_sdl
            tama_warnings
    )

    add_custom_command(
        TARGET tama_sdl_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/src/assets
            $<TARGET_FILE_DIR:tama_sdl_app>/assets
    )

endif()

# ---------------------------------------------------------------------------
# Additional packages
# ---------------------------------------------------------------------------
find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(tama_platform
    PUBLIC
    tama_core
    nlohmann_json::nlohmann_json
    PRIVATE
    tama_warnings
)

# ---------------------------------------------------------------------------
# Tests (core is testable because it never touches real time or I/O)
# ---------------------------------------------------------------------------
if(TAMA_BUILD_TESTS)
    enable_testing()

    include(FetchContent)

    FetchContent_Declare(
        doctest
        GIT_REPOSITORY https://github.com/doctest/doctest.git
        GIT_TAG v2.4.11
    )

    FetchContent_MakeAvailable(doctest)

    add_executable(tama_tests
        tests/test_main.cpp
        tests/test_needs.cpp
        tests/test_state_machine.cpp
        tests/test_minigames.cpp
    )

    target_link_libraries(tama_tests
        PRIVATE
        tama_platform
        doctest::doctest
        tama_warnings
    )

    add_test(NAME tama_tests COMMAND tama_tests)
endif()

