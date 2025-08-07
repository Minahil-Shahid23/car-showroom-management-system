#pragma once
#include "Car.h"
#include <iostream>
#include <iomanip>

using namespace std;
class Sedan : public Car {

public:
    Sedan(string name, float price, string fuel, float mileage, string color, int st, string tyret, float paintc, float tyrec, string image, float cost)
        : Car(name, price, fuel, mileage, color, st, tyret, paintc, tyrec, image, cost) {}

    static Sedan* getDefaultCars() {
        Sedan* defaultCars = new Sedan[2]{
            Sedan("Toyota Camry", 24000, "Gasoline", 30, "White", 5, "All-Season", 500, 150, "camry.jpg",20000),
            Sedan("Honda Accord", 26000, "Hybrid", 35, "Silver", 5, "All-Season", 700, 200, "accord.jpg",20000)
        };

        return defaultCars;
    }

    static int getDefaultCarsCount() {
        return 2; // Number of default cars in the array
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
