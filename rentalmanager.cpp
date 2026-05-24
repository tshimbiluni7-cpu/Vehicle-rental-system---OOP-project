#include "rentalmanager.h"
#include "car.h"
#include "motorcycle.h"

#include <QFile>
#include <QTextStream>
#include <QStringList>

RentalManager::RentalManager()
    : dataFile("vehicles.txt"),
      out(stdout),
      in(stdin)
{
    loadFromFile();
}

RentalManager::~RentalManager()
{
    saveToFile();
    for (Vehicle *v : vehicles)
        delete v;
}

void RentalManager::loadFromFile()
{
    QFile file(dataFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream fileIn(&file);
    while (!fileIn.atEnd())
    {
        QString line = fileIn.readLine().trimmed();
        if (line.isEmpty())
            continue;

        QStringList parts = line.split("|");
        if (parts[0] == "Car" && parts.size() == 8)
        {
            vehicles.append(new Car(
                parts[1], parts[2], parts[3],
                parts[4].toDouble(),
                parts[5] == "1",
                parts[6].toInt(),
                parts[7].toInt()));
        }
        else if (parts[0] == "Motorcycle" && parts.size() == 7)
        {
            vehicles.append(new Motorcycle(
                parts[1], parts[2], parts[3],
                parts[4].toDouble(),
                parts[5] == "1",
                parts[6].toInt()));
        }
    }
    file.close();
    out << "System Loaded " << vehicles.size() << " vehicle(s) from file.\n";
}

void RentalManager::saveToFile()
{
    QFile file(dataFile);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream fileOut(&file);
    for (Vehicle *v : vehicles)
        fileOut << v->toFileString() << "\n";

    file.close();
}

// ─── Helpers ─────────────────────────────────────────────────────────────────

bool RentalManager::idExists(const QString &id) const
{
    for (Vehicle *v : vehicles)
        if (v->getId() == id)
            return true;
    return false;
}

Vehicle *RentalManager::findById(const QString &id) const
{
    for (Vehicle *v : vehicles)
        if (v->getId() == id)
            return v;
    return nullptr;
}

void RentalManager::printSeparator()
{
    out << "**********************\n";
}

void RentalManager::addVehicle()
{
    printSeparator();
    out << "  Add Vehicle\n";
    printSeparator();
    out << "  1. Car\n  2. Motorcycle\n> ";
    out.flush();

    QString choice = in.readLine().trimmed();

    out << "Enter ID: ";
    out.flush();
    QString id = in.readLine().trimmed();

    if (id.isEmpty())
    {
        out << "Error! ID cannot be empty.\n";
        return;
    }
    if (idExists(id))
    {
        out << "Error! A vehicle with ID '" << id << "' already exists.\n";
        return;
    }

    out << "Enter Brand: ";
    out.flush();
    QString brand = in.readLine().trimmed();

    out << "Enter Model: ";
    out.flush();
    QString model = in.readLine().trimmed();

    out << "Enter Price per Day (R): ";
    out.flush();
    QString priceStr = in.readLine().trimmed();
    bool ok;
    double price = priceStr.toDouble(&ok);
    if (!ok || price <= 0)
    {
        out << "Error! Invalid price.\n";
        return;
    }

    if (choice == "1")
    {
        out << "Enter Number of Doors: ";
        out.flush();
        int doors = in.readLine().trimmed().toInt(&ok);
        if (!ok)
        {
            out << "Error! Invalid door count.\n";
            return;
        }

        out << "Enter Number of Seats: ";
        out.flush();
        int seats = in.readLine().trimmed().toInt(&ok);
        if (!ok)
        {
            out << "Error! Invalid seat count.\n";
            return;
        }

        vehicles.append(new Car(id, brand, model, price, false, doors, seats));
        out << "Success! Car added.\n";
    }
    else if (choice == "2")
    {
        out << "Enter Engine Capacity (CC): ";
        out.flush();
        int cc = in.readLine().trimmed().toInt(&ok);
        if (!ok)
        {
            out << "Error! Invalid engine capacity.\n";
            return;
        }

        vehicles.append(new Motorcycle(id, brand, model, price, false, cc));
        out << "Success! Motorcycle added.\n";
    }
    else
    {
        out << "Error! Invalid vehicle type.\n";
    }
}

void RentalManager::searchVehicleById()
{
    printSeparator();
    out << "  Search Vehicle by ID\n";
    printSeparator();
    out << "Enter ID: ";
    out.flush();
    QString id = in.readLine().trimmed();

    Vehicle *v = findById(id);
    if (!v)
    {
        out << "Error! No vehicle found with ID '" << id << "'.\n";
        return;
    }
    printSeparator();
    v->displayInfo();
}

void RentalManager::displayAllVehicles()
{
    printSeparator();
    out << "  All Vehicles (" << vehicles.size() << ")\n";
    printSeparator();
    if (vehicles.isEmpty())
    {
        out << "  No vehicles in system.\n";
        return;
    }
    for (Vehicle *v : vehicles)
    {
        v->displayInfo();
        printSeparator();
    }
}

void RentalManager::displayAvailableVehicles()
{
    printSeparator();
    out << "  Available Vehicles\n";
    printSeparator();
    int count = 0;
    for (Vehicle *v : vehicles)
    {
        if (!v->getIsRented())
        {
            v->displayInfo();
            printSeparator();
            count++;
        }
    }
    if (count == 0)
        out << "  No vehicles currently available.\n";
}

void RentalManager::rentVehicle()
{
    printSeparator();
    out << "  Rent Vehicle\n";
    printSeparator();
    out << "Enter Vehicle ID to rent: ";
    out.flush();
    QString id = in.readLine().trimmed();

    Vehicle *v = findById(id);
    if (!v)
    {
        out << "Error! Vehicle not found.\n";
        return;
    }
    if (v->getIsRented())
    {
        out << "Error! Vehicle '" << id << "' is already rented.\n";
        return;
    }

    v->setIsRented(true);
    saveToFile();
    out << "Success! Vehicle '" << id << "' has been rented.\n";
}

void RentalManager::returnVehicle()
{
    printSeparator();
    out << "  Return Vehicle\n";
    printSeparator();
    out << "Enter Vehicle ID to return: ";
    out.flush();
    QString id = in.readLine().trimmed();

    Vehicle *v = findById(id);
    if (!v)
    {
        out << "Error! Vehicle not found.\n";
        return;
    }
    if (!v->getIsRented())
    {
        out << "Error! Vehicle '" << id << "' is not currently rented.\n";
        return;
    }

    v->setIsRented(false);
    saveToFile();
    out << "Success! Vehicle '" << id << "' has been returned.\n";
}

// ─── Main Menu Loop ───────────────────────────────────────────────────────────

void RentalManager::run()
{
    QString choice;
    do
    {
        out << "\n";
        printSeparator();
        out << "   VEHICLE RENTAL MANAGEMENT SYSTEM\n";
        printSeparator();
        out << "  1. Add Vehicle\n"
            << "  2. Search Vehicle by ID\n"
            << "  3. Display All Vehicles\n"
            << "  4. Display Available Vehicles\n"
            << "  5. Rent Vehicle\n"
            << "  6. Return Vehicle\n"
            << "  7. Exit\n";
        printSeparator();
        out << "Enter choice: ";
        out.flush();

        choice = in.readLine().trimmed();

        if (choice == "1")
            addVehicle();
        else if (choice == "2")
            searchVehicleById();
        else if (choice == "3")
            displayAllVehicles();
        else if (choice == "4")
            displayAvailableVehicles();
        else if (choice == "5")
            rentVehicle();
        else if (choice == "6")
            returnVehicle();
        else if (choice == "7")
            out << "Goodbye! Data saved.\n";
        else
            out << "Error! Invalid option. Please enter 1-7.\n";

    } while (choice != "7");
}
