cmake_minimum_required(VERSION 3.12)
project(CodingGame)

set(RAYLIB_ROOT "C:/raylib/w64devkit" CACHE PATH "Path to the raylib MinGW package")
if(NOT EXISTS "${RAYLIB_ROOT}/include/raylib.h" OR
   NOT EXISTS "${RAYLIB_ROOT}/lib/libraylib.a")
    message(FATAL_ERROR "raylib headers or MinGW library not found under ${RAYLIB_ROOT}")
endif()

add_library(raylib STATIC IMPORTED GLOBAL)
set_target_properties(raylib PROPERTIES
    IMPORTED_LOCATION "${RAYLIB_ROOT}/lib/libraylib.a"
    INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_ROOT}/include"
)

add_executable(CodingGame
    main.cpp
    game.cpp
    entity.cpp
)
target_compile_features(CodingGame PRIVATE cxx_std_20)
target_link_libraries(CodingGame PRIVATE raylib opengl32 gdi32 winmm)

option(CODINGGAME_BUILD_TESTS "Build the GoogleTest target" OFF)
if(CODINGGAME_BUILD_TESTS)
    find_package(GTest REQUIRED)
    add_executable(CodingGameTests gtest.cpp)
    target_link_libraries(CodingGameTests PRIVATE GTest::gtest_main raylib)
endif()
