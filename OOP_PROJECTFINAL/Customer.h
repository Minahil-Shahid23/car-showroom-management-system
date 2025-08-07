#pragma once
#include "User.h"
#include "Car.h"
#include "Customer.h"
#include "LoginSystem.h"
#include "Sports.h" // Include Sports header to use getDefaultSportsCars
#include "SUV.h"
#include "Sedan.h"
#include "Feedback.h"
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

class Customer : public User {
    string username;
    string name;
    Car* cars[100];
    int carCount;

public:
    Customer()
        : User("", "", "", "", "") {
        carCount = 0;
        name = "";

        for (int i = 0; i < 100; i++) {
            cars[i] = nullptr;
        }
    }

    Customer(const string& uname, const string& pword, const string& cname, const string& fName, const string& lName, const string& mail)
        : User(uname, pword, fName, lName, mail) {
        carCount = 0;
        name = cname;

        for (int i = 0; i < 100; i++) {
            cars[i] = nullptr;
        }
    }

    ~Customer();

    string getRole() const override {
        return "Customer";
    }
    string getname() {
        return name;
    }

    void initializeCars();

    // Customer features
    void displayDashboard();
    void viewCars();
    void searchCarsByModel(sf::RenderWindow& window);
    void searchCarsByCategory();
    void displayCarsByTypeInGraphics(const string& category);
    void searchCarsByPriceRange(sf::RenderWindow& window);
    void customizeCar(sf::RenderWindow& window);
    void finalizePurchase(const string& model);
    void provideFeedback();
    void payInInstallments(sf::RenderWindow& window);
};