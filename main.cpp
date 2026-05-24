// Student number - 24741418
// Assignment:COS2614 Assessment 1

#include <QCoreApplication>
#include <QTimer>
#include "rentalmanager.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QTimer::singleShot(0, []()
                       {
        RentalManager manager;
        manager.run();
        QCoreApplication::quit(); });

    return a.exec();
}
