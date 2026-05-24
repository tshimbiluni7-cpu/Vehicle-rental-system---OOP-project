#ifndef MOTORCYCLE_H
#define MOTORCYCLE_H

#include "vehicle.h"

class Motorcycle : public Vehicle {
private:
    int engineCapacityCC;

public:
    Motorcycle(QString id, QString brand, QString model, double pricePerDay,
               bool isRented = false, int engineCC = 150);

    int getEngineCapacityCC() const;
    void setEngineCapacityCC(int cc);

    QString typeName() const override;
    void displayInfo() const override;
    QString toFileString() const override;
};

#endif // MOTORCYCLE_H
