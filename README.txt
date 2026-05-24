Student number - 24741418
Assignment:COS2614 Assessment 1

Welcome to my Vehicle rental management system

Build Instructions

Option A – Qt Creator
1. Open Qt Creator
2. File then Open File or Project then select "Vehicle rental.pro"
3. Go to "Projects" then "Run" then check "Run in terminal"
4. Click the green "Run" button

Option B – (qmake)
```bash
cd VehicleRental
qmake VehicleRental.pro
make
./VehicleRental
```

Option C – CMake
```bash
cd VehicleRental
cmake -B build
cmake --build build
./build/VehicleRental

Features
- Add Cars and Motorcycles
- Search vehicle by ID
- Display all vehicles or available only
- Rent and return vehicles
- Data auto saved to "vehicles.txt" on exit and on rent/return
- Data auto loaded from "vehicles.txt" on startup
