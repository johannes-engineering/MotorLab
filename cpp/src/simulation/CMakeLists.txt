find_package(nlohmann_json CONFIG REQUIRED)

add_library(Simulation STATIC)
add_library(TimeStep INTERFACE)

target_sources(TimeStep INTERFACE FILE_SET HEADERS FILES time_step.hpp)
target_sources(Simulation
    PRIVATE Simulation.cpp MotorFactory.cpp
    PUBLIC FILE_SET HEADERS FILES Simulation.hpp
)
target_link_libraries(Simulation PUBLIC ModelLib Controller TimeStep nlohmann_json::nlohmann_json)
