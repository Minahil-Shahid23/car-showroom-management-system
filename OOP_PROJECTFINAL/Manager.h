#pragma once
#include "User.h"
#include "Car.h"
#include "Employee.h"
#include "Customer.h"
#include <fstream>
#include<iostream>
#include <string>
#include <cstdlib> // For atof()


#define MAX_CARS 100
#define MAX_EMPLOYEES 50
#define MAX_CUSTOMERS 50

class Manager :public User
{
    Car* inventory[MAX_CARS];  // Car inventory
    Employee* employees[MAX_EMPLOYEES];  // Employees
    Customer* customers[MAX_CUSTOMERS];  // Customers
    int carCount;  // Track number of cars in inventory
    int employeeCount = 0;  // Track number of employees
    int customerCount = 0;  // Track number of customers
    float totalSales;  // Total sales amount
    float totalCost;  // Total cost of sold cars
    float profit;  // Total profit

public:
    Manager() : User("", "", "", "", "") {
        carCount = 0;
        employeeCount = 0;
        customerCount = 0;
        totalSales = 0.0;
        totalCost = 0.0;
        profit = 0.0;

        for (int i = 0; i < MAX_CARS; i++) {
            inventory[i] = nullptr; // Initialize each car pointer to nullptr
        }
        for (int i = 0; i < MAX_EMPLOYEES; i++) {
            employees[i] = nullptr; // Initialize employee pointers to nullptr
        }
        for (int i = 0; i < MAX_CUSTOMERS; i++) {
            customers[i] = nullptr; // Initialize customer pointers to nullptr
        }
    }


    //Manager(const string& uname, const string& pword, string fname, string lname, string email) : User(uname, pword, fname, lname, email) {
    //    carCount = 0;
    //    totalSales = 0;
    //    employeeCount = 0;
    //    customerCount = 0;
    //    totalCost = 0;
    //    profit = 0;
    //    for (int i = 0; i < 100; i++) {
    //        inventory[i] = nullptr; // Initialize inventory pointers to nullptr
    //        employees[i] = nullptr;
    //        customers[i] = nullptr;
    //    }
    //}

    ~Manager();
    string getRole() const override { return "Manager"; }
    void initializeCars();

    // Login functionality
    void login();


    void calculateProfit() {
        float totalSales = 0.0;
        float totalCost = 0.0;

        std::ifstream salesFile("sales.txt");
        if (!salesFile.is_open()) {
            std::cout << "Error: Could not open sales.txt for reading." << std::endl;
            return;
        }

        std::string line;
        float salePrice = 0.0, costPrice = 0.0;
        bool saleFound = false, costFound = false;

        while (std::getline(salesFile, line)) {
            // Trim whitespace
            line.erase(0, line.find_first_not_of(" \t"));
            line.erase(line.find_last_not_of(" \t") + 1);

            // Extract Sale Price
            if (line.find("Price: $") != std::string::npos && !saleFound) {
                size_t pos = line.find("$") + 1;
                salePrice = std::stof(line.substr(pos));
                saleFound = true;
            }

            // Extract Cost Price
            if (line.find("CPrice: $") != std::string::npos && !costFound) {
                size_t pos = line.find("$") + 1;
                costPrice = std::stof(line.substr(pos));
                costFound = true;
            }

            // Process transaction when both prices are found
            if (saleFound && costFound) {
                totalSales += salePrice;
                totalCost += costPrice;

                // Log processed transaction
                std::cout << "Processed Transaction - Sale Price: $" << salePrice
                    << ", Cost Price: $" << costPrice << std::endl;

                // Reset flags and values for next transaction
                salePrice = 0.0;
                costPrice = 0.0;
                saleFound = false;
                costFound = false;
            }
        }

        salesFile.close();

        // Calculate and display profit
        float profit = totalSales - totalCost;
        std::cout << "Total Sales: $" << totalSales << std::endl;
        std::cout << "Total Cost: $" << totalCost << std::endl;
        std::cout << "Profit: $" << profit << std::endl;
    }


    //void saveSalesData();
    void generateSalesReport();
    void viewStockReport() const;
    void displayDashboard();
    void generateInventoryReport();


    void analyzeCustomerFeedback();
    void stockAlert(int threshold);
    void applyDiscounts(const string& model, float discountPercentage);

    void exportToCSV();

    void addCarToInventory(string model, float price, string fuel, float mileage, string color/*, string feat[5]*/, int stock, string tyreType, float paintCost, float tyreCost, string image, float cost);
    void addEmployee(Employee* employee);
    void viewInventory();

};
