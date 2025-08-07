#include "Car.h"
#include <iostream>
#include <iomanip>
//#include "SFML\Graphics.hpp"
//#include "SFML\Window.hpp"
//#include "SFML\System.hpp"

// Display car information
void Car::displayInfo() {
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
