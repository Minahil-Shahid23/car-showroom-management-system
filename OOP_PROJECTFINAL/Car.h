#pragma once
#include <string>
#include <iostream>
//#include <SFML/Graphics.hpp>  // Include SFML graphics for image rendering
using namespace std;

class Car
{
protected:
    string modelName;
    float price;
    string fuelType;
    float mileage;
    string color;
    /*  string features[5];*/
    int stock;
    string tyreType;
    float paintCost;
    float tyreCost;
    string carImage; // Path to the image file for the car
    float costPrice;

public:

    Car() {
        modelName = "";
        price = 0;
        fuelType = "";
        mileage = 0;
        color = "";
        stock = 0;
        tyreType = "";
        paintCost = 0;
        tyreCost = 0;
        costPrice = 0.0;
        carImage = "";
    }
    // Constructor to include car image
    Car(string name, float price, string fuel, float mileage, string color, int st, string tyret, float paintc, float tyrec, string image, float cost) {
        modelName = name;
        this->price = price;
        fuelType = fuel;
        this->mileage = mileage;
        this->color = color;
        stock = st;
        tyreType = tyret;
        this->paintCost = paintc;
        this->tyreCost = tyrec;
        this->costPrice = cost;
        this->carImage = image;
    }

    virtual void displayInfo();
    virtual ~Car() {}

    // New method to display car info and show the car image
    //void displayInfoWithGraphics();

    // Other getter and setter methods...
    string getmodel() { return modelName; }
    void setPrice(float p) { price = p; }
    float getprice() { return price; }
    float getmileage() { return mileage; }
    string getfuel() { return fuelType; }
    void setcolor(string c) { color = c; }
    string getcolor() { return color; }
    /* string getfeat(int i) { return features[i]; }*/
    void setTyreType(string tt) { tyreType = tt; }
    string getTyreType() { return tyreType; }
    float getTyreCost() { return tyreCost; }
    float getPaintCost() { return paintCost; }
    void setStock(int s) { stock = s; }
    int getStock() { return stock; }
    float getCost() {
        return costPrice;
    }

    string getimage() {
        return carImage;
    }
    // Method to display car image using SFML
   // void showCarImage();
};