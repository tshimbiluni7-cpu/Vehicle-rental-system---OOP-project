QT -= gui
QT += core

CONFIG += c++17 console
CONFIG -= app_bundle

TARGET = VehicleRental

SOURCES += \
    main.cpp \
    vehicle.cpp \
    car.cpp \
    motorcycle.cpp \
    rentalmanager.cpp

HEADERS += \
    vehicle.h \
    car.h \
    motorcycle.h \
    rentalmanager.h
