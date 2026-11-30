# MotorLab
**Status: Work in Progress**

A modular simulation and control platform for electric motor systems, developed using C++ and Python.

The project explores numerical simulation, motor control algorithms, software architecture, and the integration of Python-based graphical interfaces with C++ simulation applications.

A long-term objective is to enable the control of a physical motor and the comparison of experimental measurements with simulation results to evaluate and validate the developed models and control algorithms.

## Features
- C++ simulation engine for electric motor models
- Motor control algorithms

Planned:
- Python GUI for simulation configuration and results visualization
- CSV-based simulation data exchange
- SQLite database for motor parameter management
- Simulation results visualization and analysis

## Technology Stack
- **C++20 / CMake:** Simulation engine and build system
- **Mermaid / arc42:** Software architecture documentation
- **Git:** Versioning
- **GitHub Actions:** Automated C++ builds and tests on Windows x64

Planned:
- **Python:** GUI, simulation orchestration and data analysis
- **SQLite / SQL:** Motor parameter persistence

## Project Status
This project is under active development. Features and architectural decisions may change as development progresses.

See the project roadmap and commit history for development progress.

## Getting Started

To build MotorLab, install CMake 3.23 or newer, a C++20 toolchain, and vcpkg.
The C++ project declares its dependencies (`nlohmann-json` and `gtest`)
in [cpp/vcpkg.json](cpp/vcpkg.json).
With the vcpkg toolchain enabled, CMake uses the manifest in its source
directory (`cpp/`) and vcpkg installs both packages during configuration.

Set the `CMAKE_TOOLCHAIN_FILE` environment variable to the absolute path of
`scripts/buildsystems/vcpkg.cmake` in your vcpkg installation. From the
repository root, run these commands with a fresh `build/` directory.

```sh
cmake -S cpp -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Run the `MotorLab` executable (`MotorLab.exe` on Windows) from `build/` or
`build/Debug/`, depending on your CMake generator.

The example simulates ten seconds of PID-controlled DC motor operation and prints 
the angular acceleration, velocity, and position at each millisecond. Press Enter 
after the final sample to exit.

## Roadmap
- [x] Create a first version of the software architecture documentation
- [x] Implement a first electric motor model in C++
- [x] Implement a first control algorithm (PID) in C++
- [x] Create first tests for the existing components
- [x] Implement a GitHub Actions workflow for building and testing
- [x] Introduce a simulation layer between the application entry point and the motor model/controllers
- [ ] Export simulation results as CSV
- [ ] Define and implement the C++ CLI (JSON parameter)
- [ ] Add a simple Python interface for configuration and visualization
- [ ] Add SQLite-based motor parameter management
- [ ] Extend the simulation to additional motor types
- [ ] Extend and improve the control algorithms

## Further Documentation
- [Software Architecture](docs/architecture/)
