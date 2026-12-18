cmake_minimum_required(VERSION 3.24)
project(PPOISLab1 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Статическая библиотека времени выполнения: готовый exe не требует IDE.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(CTest)

add_library(LabOptions INTERFACE)
if(MSVC)
    target_compile_options(LabOptions INTERFACE /W4 /utf-8 /permissive-)
else()
    target_compile_options(LabOptions INTERFACE -Wall -Wextra -Wpedantic)
endif()

add_library(RectangleCore STATIC src/Rectangle.cpp)
target_include_directories(RectangleCore PUBLIC include)
target_link_libraries(RectangleCore PUBLIC LabOptions)

add_library(SetCore STATIC src/Set.cpp src/SetElement.cpp src/SetParser.cpp)
target_include_directories(SetCore PUBLIC include)
target_link_libraries(SetCore PUBLIC LabOptions)

add_library(AppUI STATIC
    src/ConsoleIO.cpp
    src/RectangleMenu.cpp
    src/SetMenu.cpp
    src/MainMenu.cpp
)
target_include_directories(AppUI PUBLIC include)
target_link_libraries(AppUI PUBLIC RectangleCore SetCore LabOptions)

add_executable(ppois-lab1 src/main.cpp)
target_link_libraries(ppois-lab1 PRIVATE AppUI)

if(BUILD_TESTING)
    find_package(GTest 1.15 QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt OFF CACHE BOOL "Use the same runtime as the app" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
            URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()
    add_executable(AllTests tests/test_rectangle.cpp tests/test_set.cpp tests/test_menu.cpp)
    target_link_libraries(AllTests PRIVATE AppUI GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(AllTests DISCOVERY_TIMEOUT 60)

    add_test(NAME CLI.Smoke
        COMMAND "${CMAKE_COMMAND}"
            "-DAPP=$<TARGET_FILE:ppois-lab1>"
            "-DSCRIPT=${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke_input.txt"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_smoke.cmake"
    )
endif()
