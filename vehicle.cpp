#include "vehicle.h"
#include <QTextStream>

Vehicle::Vehicle(QString id, QString brand, QString model, double pricePerDay, bool isRented)
    : id(id), brand(brand), model(model), pricePerDay(pricePerDay), isRented(isRented) {}

QString Vehicle::getId() const { return id; }
QString Vehicle::getBrand() const { return brand; }
QString Vehicle::getModel() const { return model; }
double Vehicle::getPricePerDay() const { return pricePerDay; }
bool Vehicle::getIsRented() const { return isRented; }

void Vehicle::setId(const QString &id) { this->id = id; }
void Vehicle::setBrand(const QString &brand) { this->brand = brand; }
void Vehicle::setModel(const QString &model) { this->model = model; }
void Vehicle::setPricePerDay(double price) { this->pricePerDay = price; }
void Vehicle::setIsRented(bool rented) { this->isRented = rented; }

void Vehicle::displayInfo() const {
    QTextStream out(stdout);
    out << "  ID      : " << id << "\n"
        << "  Type    : " << typeName() << "\n"
        << "  Brand   : " << brand << "\n"
        << "  Model   : " << model << "\n"
        << "  Price   : R" << pricePerDay << " per day\n"
        << "  Status  : " << (isRented ? "Rented" : "Available") << "\n";
}
