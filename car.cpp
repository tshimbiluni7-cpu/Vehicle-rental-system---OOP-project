#include "car.h"
#include <QTextStream>

Car::Car(QString id, QString brand, QString model, double pricePerDay,
         bool isRented, int doors, int seats)
    : Vehicle(id, brand, model, pricePerDay, isRented),
      numberOfDoors(doors), numberOfSeats(seats) {}

int Car::getNumberOfDoors() const { return numberOfDoors; }
int Car::getNumberOfSeats() const { return numberOfSeats; }
void Car::setNumberOfDoors(int doors) { this->numberOfDoors = doors; }
void Car::setNumberOfSeats(int seats) { this->numberOfSeats = seats; }

QString Car::typeName() const { return "Car"; }

void Car::displayInfo() const {
    Vehicle::displayInfo();
    QTextStream out(stdout);
    out << "  Doors   : " << numberOfDoors << "\n"
        << "  Seats   : " << numberOfSeats << "\n";
}

QString Car::toFileString() const {
    return QString("Car|%1|%2|%3|%4|%5|%6|%7")
        .arg(getId())
        .arg(getBrand())
        .arg(getModel())
        .arg(getPricePerDay())
        .arg(getIsRented() ? "1" : "0")
        .arg(numberOfDoors)
        .arg(numberOfSeats);
}
