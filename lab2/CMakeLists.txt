cmake_minimum_required(VERSION 3.24)
project(PPOISLab2 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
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

file(GLOB_RECURSE DOMAIN_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(FILTER DOMAIN_SOURCES EXCLUDE REGEX "/(ui/|main\\.cpp)")
add_library(RepairCore STATIC ${DOMAIN_SOURCES})
target_include_directories(RepairCore PUBLIC include)
target_link_libraries(RepairCore PUBLIC LabOptions)

add_library(RepairUI STATIC src/ui/ConsoleIO.cpp src/ui/RepairMenu.cpp src/ui/DemoFirm.cpp)
target_link_libraries(RepairUI PUBLIC RepairCore)
add_executable(ppois-lab2 src/main.cpp)
target_link_libraries(ppois-lab2 PRIVATE RepairUI)

if(BUILD_TESTING)
    find_package(GTest 1.15 QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt OFF CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
            URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()
    file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/test_*.cpp)
    add_executable(AllTests ${TEST_SOURCES})
    target_link_libraries(AllTests PRIVATE RepairUI GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(AllTests DISCOVERY_TIMEOUT 60)
    add_test(NAME CLI.Smoke COMMAND "${CMAKE_COMMAND}"
        "-DAPP=$<TARGET_FILE:ppois-lab2>" "-DSCRIPT=${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke_input.txt"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_smoke.cmake")
endif()
