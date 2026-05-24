cmake_minimum_required(VERSION 3.16)
project(VehicleRental VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(VehicleRental
    main.cpp
    vehicle.h vehicle.cpp
    car.h car.cpp
    motorcycle.h motorcycle.cpp
    rentalmanager.h rentalmanager.cpp
)

target_link_libraries(VehicleRental PRIVATE Qt6::Core)

set_target_properties(VehicleRental PROPERTIES
    WIN32_EXECUTABLE FALSE
)
