#ifndef CAR_H
#define CAR_H

#include "vehicle.h"

class Car : public Vehicle {
private:
    int numberOfDoors;
    int numberOfSeats;

public:
    Car(QString id, QString brand, QString model, double pricePerDay,
        bool isRented = false, int doors = 4, int seats = 5);

    int getNumberOfDoors() const;
    int getNumberOfSeats() const;
    void setNumberOfDoors(int doors);
    void setNumberOfSeats(int seats);

    QString typeName() const override;
    void displayInfo() const override;
    QString toFileString() const override;
};

#endif // CAR_H
