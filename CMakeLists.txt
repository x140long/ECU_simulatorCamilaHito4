cmake_minimum_required(VERSION 3.10)
project(ECUGateway LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Libreria con todo el codigo del sistema (menos main)
add_library(ecu_core
    src/sensor.cpp
    src/VehicleSimulator.cpp
    src/ECUgateway.cpp
    src/ECUcontrol.cpp
    src/dashboard.cpp
)

# Donde estan los headers (.h)
target_include_directories(ecu_core PUBLIC include)

# Ejecutable: solo main.cpp, que usa la libreria
add_executable(ECUGateway src/main.cpp)
target_link_libraries(ECUGateway PRIVATE ecu_core)