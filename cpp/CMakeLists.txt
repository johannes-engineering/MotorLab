cmake_minimum_required(VERSION 3.23)

project(MotorLab)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(src/maths)
add_subdirectory(src/simulation)
add_subdirectory(src/model)
add_subdirectory(src/controller)

add_library(MotorLabProgram STATIC src/program.cpp)
target_sources(MotorLabProgram PUBLIC FILE_SET HEADERS BASE_DIRS src FILES src/program.hpp)
target_link_libraries(MotorLabProgram PUBLIC Simulation)

enable_testing()
add_subdirectory(tests)

add_executable(MotorLab
    src/main.cpp
)

target_link_libraries(MotorLab
    PRIVATE
        MotorLabProgram
)
