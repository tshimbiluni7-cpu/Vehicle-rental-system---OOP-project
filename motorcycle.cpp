#include "motorcycle.h"
#include <QTextStream>

Motorcycle::Motorcycle(QString id, QString brand, QString model, double pricePerDay,
                       bool isRented, int engineCC)
    : Vehicle(id, brand, model, pricePerDay, isRented), engineCapacityCC(engineCC) {}

int Motorcycle::getEngineCapacityCC() const { return engineCapacityCC; }
void Motorcycle::setEngineCapacityCC(int cc) { this->engineCapacityCC = cc; }

QString Motorcycle::typeName() const { return "Motorcycle"; }

void Motorcycle::displayInfo() const {
    Vehicle::displayInfo();
    QTextStream out(stdout);
    out << "  Engine  : " << engineCapacityCC << "cc\n";
}

QString Motorcycle::toFileString() const {
    return QString("Motorcycle|%1|%2|%3|%4|%5|%6")
        .arg(getId())
        .arg(getBrand())
        .arg(getModel())
        .arg(getPricePerDay())
        .arg(getIsRented() ? "1" : "0")
        .arg(engineCapacityCC);
}
