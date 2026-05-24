#ifndef VEHICLE_H
#define VEHICLE_H

#include <QString>

class Vehicle {
private:
    QString id;
    QString brand;
    QString model;
    double pricePerDay;
    bool isRented;

public:
    Vehicle(QString id, QString brand, QString model, double pricePerDay, bool isRented = false);
    virtual ~Vehicle() {}

    // Getters
    QString getId() const;
    QString getBrand() const;
    QString getModel() const;
    double getPricePerDay() const;
    bool getIsRented() const;

    // Setters
    void setId(const QString &id);
    void setBrand(const QString &brand);
    void setModel(const QString &model);
    void setPricePerDay(double price);
    void setIsRented(bool rented);

    // Pure virtual
    virtual QString typeName() const = 0;

    // Virtual display
    virtual void displayInfo() const;
    virtual QString toFileString() const = 0;
};

#endif // VEHICLE_H
