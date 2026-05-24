#ifndef RENTALMANAGER_H
#define RENTALMANAGER_H

#include <QVector>
#include <QTextStream>
#include "vehicle.h"

class RentalManager {
private:
    QVector<Vehicle*> vehicles;
    QString dataFile;
    QTextStream out;
    QTextStream in;

    void loadFromFile();
    void saveToFile();

    void addVehicle();
    void searchVehicleById();
    void displayAllVehicles();
    void displayAvailableVehicles();
    void rentVehicle();
    void returnVehicle();

    bool idExists(const QString &id) const;
    Vehicle* findById(const QString &id) const;
    void printSeparator();

public:
    RentalManager();
    ~RentalManager();
    void run();
};

#endif // RENTALMANAGER_H
