#pragma once
#include "User.h"
#include "Car.h"
class Employee :public User
{
	Car* inventory[100];
	int carCount;
	int totalSales;
public:
	Employee()
		: User("", "", "", "", "") { // Call the default constructor of User
		carCount = 0;
		totalSales = 0;

		for (int i = 0; i < 100; i++) {
			inventory[i] = nullptr; // Initialize each car pointer to nullptr

		}
	}

	Employee(const string& uname, const string& pword, string fname, string lname, string email) : User(uname, pword, fname, lname, email) {
		carCount = 0;
		totalSales = 0;
		for (int i = 0; i < 100; i++) {
			inventory[i] = nullptr; // Initialize inventory pointers to nullptr
		}
	}

	string getRole() const override { return "Employee"; }
	string getName() const {
		return username; // Assuming 'username' is protected in the User class
	}
	void login();


	void initializeCars();
	void checkStock(const string& model);
	void updateInventory(const string& model, int newStock, float newPrice = -1,
		const string& fuel = "", float mileage = 0,
		const string& color = "",
		int st = 0, const string& tyret = "",
		float paintc = 0, float tyrec = 0, string image = "", float cost = 0.0);
	void addCar(string model, float price, string fuel, float mileage, string color, int st, string tyret, float paintc, float tyrec, string image, float cost);
	void viewInventory() const;
	void managePromotions(const string& model, float discountPercentage);
	void notifyLowStock(int threshold) const;
	void generateSalesReport();
	//void generateRestockingRequest(int threshold);
	void viewFeedback();
	~Employee();
	//void handleEmployeeActions();
	int getTotalSales() const {
		return totalSales;
	}
	void displayEmployeeMenu();
};