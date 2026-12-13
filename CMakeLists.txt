cmake_minimum_required(VERSION 3.26)

project(component_based_arch VERSION 1.0.0 LANGUAGES CXX)

if(WIN32)
    # SonarLint support for CMake requires the following flag to be set on.
    #(see https://community.sonarsource.com/t/sonarlint-for-visual-studio-v4-38-support-cmake-projects/50127)
    set (CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(src/engine)
add_subdirectory(src/assets)
add_subdirectory(src/main)
