#pragma once
#include "Car.h"
#include <iostream>
#include <iomanip>

using namespace std;
// Derived class: Sports
class Sports : public Car {
public:
    Sports(string name, float price, string fuel, float mileage, string color, int st, string tyret, float paintc, float tyrec, string image, float cost) : Car(name, price, fuel, mileage, color, st, tyret, paintc, tyrec, image, cost) {}

    static Sports* getDefaultSportsCars() {
        Sports* defaultSportsCars = new Sports[2]{
            Sports("Ford Mustang", 35000, "Gasoline", 22, "Red", 2, "Performance", 1000, 300, "mustang.jpg",30000),
            Sports("Chevrolet Corvette", 60000, "Gasoline", 18, "Blue", 2, "Performance", 1500, 400, "corvette.jpg",55000)
        };

        return defaultSportsCars;
    }

    static int getDefaultSportsCarsCount() {
        return 2; // Number of default sports cars
    }

    void displayInfo() {

        cout << "\n----------------------------------------------------------\n";
        cout << "Car Details\n";
        cout << "----------------------------------------------------------\n";
        cout << setw(15) << left << "Model Name" << ": " << modelName << endl;
        cout << setw(15) << left << "Price" << ": $" << price << endl;
        cout << setw(15) << left << "Fuel Type" << ": " << fuelType << endl;
        cout << setw(15) << left << "Mileage" << ": " << mileage << " km/l" << endl;
        cout << setw(15) << left << "Color" << ": " << color << endl;

        /* cout << setw(15) << left << "Features" << ": ";
         for (int i = 0; i < 5; ++i) {
             if (!features[i].empty()) {
                 cout << features[i];
                 if (i < 4) cout << ", ";
             }
         }
         cout << endl;*/

        cout << "----------------------------------------------------------\n";

    }
};


