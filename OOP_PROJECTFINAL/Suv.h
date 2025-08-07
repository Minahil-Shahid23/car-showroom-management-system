#pragma once
#include "Car.h"
#include <iostream>
#include <iomanip>
using namespace std;


// Derived class: SUV
class SUV : public Car {
public:
    SUV(string name, float price, string fuel, float mileage, string color, int st, string tyret, float paintc, float tyrec, string image, float cost) : Car(name, price, fuel, mileage, color, st, tyret, paintc, tyrec, image, cost) {}

    static SUV* getDefaultSUVs() {
        SUV* defaultSUVs = new SUV[2]{
            SUV("Toyota Highlander", 45000, "Hybrid", 28, "Black", 7, "All-Terrain", 800, 250, "highlander.jpg",40000),
            SUV("Honda Pilot", 47000, "Gasoline", 22, "Silver", 7, "All-Terrain", 600, 230, "pilot.jpg",40000)
        };

        return defaultSUVs;
    }

    static int getDefaultSUVsCount() {
        return 2; // Number of default SUVs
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

        /* cout << setw(15) << left << "Features" << ": ";*/
        /* for (int i = 0; i < 5; ++i) {
             if (!features[i].empty()) {
                 cout << features[i];
                 if (i < 4) cout << ", ";
             }
         }
         cout << endl;*/

        cout << "----------------------------------------------------------\n";

    }
};
