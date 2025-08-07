#include "Employee.h"
#include <iostream>
#include"Car.h"
#include <fstream>
#include "Feedback.h"
#include <string>
#include"Sedan.h"
#include"Sports.h"
#include "Suv.h"
#include <iomanip>
#include "LoginSystem.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <sstream>
const int MAX_CARS = 10;
using namespace std;

void Employee::login() {
    LoginSystem loginSystem; // Instantiate LoginSystem
    cout << "Employee Login:\n";
    loginSystem.login(getRole());
}


void Employee::displayEmployeeMenu() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Employee Dashboard");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return;
    }

    sf::RectangleShape buttons[9];
    sf::Text labels[9];
    float buttonWidth = 300.0f;
    float buttonHeight = 60.0f;

    // Button styles
    for (int i = 0; i < 9; ++i) {
        buttons[i].setSize(sf::Vector2f(buttonWidth, buttonHeight));
        buttons[i].setFillColor(sf::Color(70, 130, 180)); // steel blue
        buttons[i].setOutlineColor(sf::Color::White);
        buttons[i].setOutlineThickness(2);

        labels[i].setFont(font);
        labels[i].setCharacterSize(20);
        labels[i].setFillColor(sf::Color::White);
    }

    // Button positions (two columns)
    float leftColumnX = 100, rightColumnX = 500, buttonStartY = 100, buttonSpacing = 65;
    for (int i = 0; i < 5; ++i) buttons[i].setPosition(leftColumnX, buttonStartY + i * buttonSpacing);
    for (int i = 5; i < 8; ++i) buttons[i].setPosition(rightColumnX, buttonStartY + (i - 5) * buttonSpacing);
    buttons[8].setPosition((window.getSize().x - buttonWidth) / 2, 500);  // Logout centered bottom

    buttons[8].setFillColor(sf::Color(255, 69, 0));  // Bright red for logout
    labels[8].setFillColor(sf::Color::White);

    // Button labels
    std::string labelTexts[] = {
        "View Inventory", "Check Stock by Model", "Update Inventory", "Add New Car",
        "Manage Promotions", "Notify Low Stock", "Generate Sales Report", "View Feedback",
        "Logout"
    };

    for (int i = 0; i < 9; ++i) {
        labels[i].setString(labelTexts[i]);
        labels[i].setPosition(
            buttons[i].getPosition().x + (buttonWidth - labels[i].getLocalBounds().width) / 2,
            buttons[i].getPosition().y + (buttonHeight - labels[i].getLocalBounds().height) / 2 - 5
        );
    }

    // Title customization
    sf::Text title("Employee Dashboard", font, 40);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 30);

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                for (int i = 0; i < 9; ++i) {
                    if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                        switch (i) {
                        case 0: viewInventory(); break;
                        case 1: {
                            std::string model;
                            std::cin.ignore();
                            std::cout << "Enter model name to check stock: ";
                            std::getline(std::cin, model);
                            checkStock(model);
                            break;
                        }                       case 2: { // Update Inventory
                            sf::RenderWindow inventoryWindow(sf::VideoMode(900, 600), "Update Inventory");

                            // Load font
                            sf::Font font;
                            if (!font.loadFromFile("arial.ttf")) {
                                std::cerr << "Error loading font!" << std::endl;
                                return;
                            }

                            // Background
                            sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
                            background.setFillColor(sf::Color(0, 0, 50)); // Dark blue

                            // Title
                            sf::Text title("Update Inventory", font, 36);
                            title.setFillColor(sf::Color::Cyan);
                            title.setStyle(sf::Text::Bold);
                            title.setOutlineColor(sf::Color::Black);
                            title.setOutlineThickness(2);
                            title.setPosition((900 - title.getLocalBounds().width) / 2, 30.f);

                            // Input fields
                            sf::RectangleShape inputBoxes[3];
                            sf::Text inputLabels[3], inputTexts[3];
                            std::string inputBuffers[3] = { "", "", "" };

                            const std::string labels[] = { "Model Name:", "New Stock:", "New Price:" };
                            const float startX = 100.f, startY = 120.f, boxWidth = 700.f, boxHeight = 50.f, spacing = 100.f;

                            for (int i = 0; i < 3; ++i) {
                                inputBoxes[i].setSize(sf::Vector2f(boxWidth, boxHeight));
                                inputBoxes[i].setFillColor(sf::Color::White);
                                inputBoxes[i].setOutlineColor(sf::Color::Cyan);
                                inputBoxes[i].setOutlineThickness(2.f);
                                inputBoxes[i].setPosition(startX, startY + i * spacing);

                                inputLabels[i].setFont(font);
                                inputLabels[i].setCharacterSize(22);
                                inputLabels[i].setFillColor(sf::Color::White);
                                inputLabels[i].setString(labels[i]);
                                inputLabels[i].setPosition(startX, startY + i * spacing - 35.f);

                                inputTexts[i].setFont(font);
                                inputTexts[i].setCharacterSize(20);
                                inputTexts[i].setFillColor(sf::Color::Black);
                                inputTexts[i].setPosition(startX + 10.f, startY + i * spacing + 10.f);
                            }

                            // Submit button
                            sf::RectangleShape submitButton(sf::Vector2f(300.f, 60.f));
                            submitButton.setFillColor(sf::Color(70, 130, 180)); // Steel Blue
                            submitButton.setOutlineColor(sf::Color::White);
                            submitButton.setOutlineThickness(2);
                            submitButton.setPosition((900 - 300) / 2, 450.f);

                            sf::Text submitText("Submit", font, 24);
                            submitText.setFillColor(sf::Color::White);
                            submitText.setStyle(sf::Text::Bold);
                            submitText.setPosition(submitButton.getPosition().x + 100.f, submitButton.getPosition().y + 15.f);

                            sf::Text message("", font, 20);
                            message.setPosition(startX, 530.f);

                            bool isSubmitted = false;
                            int activeBox = 0;

                            while (inventoryWindow.isOpen()) {
                                sf::Event event;
                                sf::Vector2i mousePos = sf::Mouse::getPosition(inventoryWindow);

                                while (inventoryWindow.pollEvent(event)) {
                                    if (event.type == sf::Event::Closed) {
                                        inventoryWindow.close();
                                    }

                                    // Text input
                                    if (event.type == sf::Event::TextEntered && !isSubmitted) {
                                        if (event.text.unicode == '\b' && !inputBuffers[activeBox].empty()) {
                                            inputBuffers[activeBox].pop_back();
                                        }
                                        else if (event.text.unicode >= 32 && event.text.unicode <= 126) {
                                            inputBuffers[activeBox] += static_cast<char>(event.text.unicode);
                                        }
                                        inputTexts[activeBox].setString(inputBuffers[activeBox]);
                                    }

                                    // Mouse click
                                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                                        for (int i = 0; i < 3; ++i) {
                                            if (inputBoxes[i].getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                                                activeBox = i;
                                            }
                                        }

                                        // Submit button clicked
                                        if (submitButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                                            isSubmitted = true;

                                            try {
                                                std::string model = inputBuffers[0];
                                                int newStock = std::stoi(inputBuffers[1]);
                                                float newPrice = std::stof(inputBuffers[2]);

                                                updateInventory(model, newStock, newPrice);

                                                message.setString("Inventory updated successfully!");
                                                message.setFillColor(sf::Color::Green);
                                            }
                                            catch (...) {
                                                message.setString("Error: Invalid input!");
                                                message.setFillColor(sf::Color::Red);
                                            }
                                        }
                                    }
                                }

                                // Hover effect on button
                                if (submitButton.getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                                    submitButton.setFillColor(sf::Color(100, 149, 237));
                                }
                                else {
                                    submitButton.setFillColor(sf::Color(70, 130, 180));
                                }

                                // Draw
                                inventoryWindow.clear();
                                inventoryWindow.draw(background);
                                inventoryWindow.draw(title);
                                for (int i = 0; i < 3; ++i) {
                                    inventoryWindow.draw(inputBoxes[i]);
                                    inventoryWindow.draw(inputLabels[i]);
                                    inventoryWindow.draw(inputTexts[i]);
                                }
                                inventoryWindow.draw(submitButton);
                                inventoryWindow.draw(submitText);
                                inventoryWindow.draw(message);
                                inventoryWindow.display();
                            }

                            break;
                        }

                        case 3: {
                            sf::Font font;
                            if (!font.loadFromFile("Arial.ttf")) {
                                std::cout << "Error loading font\n";
                                return;
                            }

                            sf::RenderWindow window(sf::VideoMode(900, 600), "Add Car to Inventory");

                            sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
                            background.setFillColor(sf::Color(0, 0, 50));

                            sf::Text title("Add Car to Inventory", font, 36);
                            title.setFillColor(sf::Color::Cyan);
                            title.setStyle(sf::Text::Bold);
                            title.setOutlineColor(sf::Color::Black);
                            title.setOutlineThickness(2);
                            title.setPosition(250.f, 20.f);

                            const int fieldCount = 11;
                            sf::Text labels[fieldCount];
                            sf::RectangleShape inputBoxes[fieldCount];
                            std::string inputs[fieldCount] = {};
                            int activeField = 0;

                            std::string labelTexts[fieldCount] = {
                                "Car Model:", "Category (Sedan/SUV/Sports):", "Stock Quantity:",
                                "Price ($):", "Fuel Type (Petrol/Diesel/Electric):", "Mileage (km/l):",
                                "Color:", "Tire Type:", "Paint Cost ($):", "Tire Cost ($):", "Car Cost ($):"
                            };

                            float startY = 80.f, spacingY = 40.f;
                            for (int i = 0; i < fieldCount; i++) {
                                labels[i].setFont(font);
                                labels[i].setString(labelTexts[i]);
                                labels[i].setCharacterSize(18);
                                labels[i].setFillColor(sf::Color::White);
                                labels[i].setPosition(40.f, startY + i * spacingY);

                                inputBoxes[i].setSize(sf::Vector2f(600.f, 30.f));
                                inputBoxes[i].setFillColor(sf::Color::White);
                                inputBoxes[i].setOutlineColor(sf::Color::Black);
                                inputBoxes[i].setOutlineThickness(2.f);
                                inputBoxes[i].setPosition(260.f, startY + i * spacingY);
                            }

                            sf::RectangleShape submitButton(sf::Vector2f(200.f, 50.f));
                            submitButton.setFillColor(sf::Color(0, 153, 76));
                            submitButton.setPosition(350.f, startY + fieldCount * spacingY + 10.f);

                            sf::Text submitText("Submit", font, 22);
                            submitText.setFillColor(sf::Color::White);
                            submitText.setPosition(submitButton.getPosition().x + 60.f, submitButton.getPosition().y + 10.f);

                            while (window.isOpen()) {
                                sf::Event event;
                                while (window.pollEvent(event)) {
                                    if (event.type == sf::Event::Closed)
                                        window.close();

                                    if (event.type == sf::Event::KeyPressed) {
                                        if (event.key.code == sf::Keyboard::Up && activeField > 0) activeField--;
                                        if (event.key.code == sf::Keyboard::Down && activeField < fieldCount - 1) activeField++;
                                    }

                                    if (event.type == sf::Event::TextEntered) {
                                        if (event.text.unicode == '\b' && !inputs[activeField].empty()) {
                                            inputs[activeField].pop_back();
                                        }
                                        else if (event.text.unicode < 128 && event.text.unicode != '\b') {
                                            inputs[activeField] += static_cast<char>(event.text.unicode);
                                        }
                                    }

                                    if (event.type == sf::Event::MouseButtonPressed) {
                                        if (submitButton.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                                            try {
                                                string model = inputs[0], category = inputs[1], fuel = inputs[4];
                                                string color = inputs[6], tireType = inputs[7];
                                                int stock = stoi(inputs[2]);
                                                float price = stof(inputs[3]), mileage = stof(inputs[5]);
                                                float paintCost = stof(inputs[8]), tireCost = stof(inputs[9]), cost = stof(inputs[10]);

                                                addCar(model, price, fuel, mileage, color, stock, tireType, paintCost, tireCost, "car.jpg", cost);

                                                sf::Text success("Car added successfully!", font, 22);
                                                success.setFillColor(sf::Color::Green);
                                                success.setPosition(300.f, 530.f);
                                                window.draw(success);
                                                window.display();
                                                sf::sleep(sf::seconds(2));
                                                window.close();
                                            }
                                            catch (...) {
                                                sf::Text error("Error: Invalid input!", font, 22);
                                                error.setFillColor(sf::Color::Red);
                                                error.setPosition(300.f, 530.f);
                                                window.draw(error);
                                                window.display();
                                                sf::sleep(sf::seconds(2));
                                            }
                                        }
                                    }
                                }

                                for (int i = 0; i < fieldCount; i++) {
                                    inputBoxes[i].setOutlineColor(i == activeField ? sf::Color(100, 149, 237) : sf::Color::Black);
                                }

                                window.clear();
                                window.draw(background);
                                window.draw(title);
                                for (int i = 0; i < fieldCount; i++) {
                                    window.draw(labels[i]);
                                    window.draw(inputBoxes[i]);
                                    sf::Text userInput(inputs[i], font, 18);
                                    userInput.setFillColor(sf::Color::Black);
                                    userInput.setPosition(inputBoxes[i].getPosition().x + 5.f, inputBoxes[i].getPosition().y + 5.f);
                                    window.draw(userInput);
                                }
                                window.draw(submitButton);
                                window.draw(submitText);
                                window.display();
                            }
                            break;
                        }
                        case 4: {
                            sf::Font font;
                            if (!font.loadFromFile("Arial.ttf")) {
                                std::cout << "Error loading font\n";
                                break;
                            }

                            sf::RenderWindow window(sf::VideoMode(900, 600), "Apply Discount");

                            sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
                            background.setFillColor(sf::Color(0, 0, 50));

                            sf::Text title("Apply Discount", font, 36);
                            title.setFillColor(sf::Color::Cyan);
                            title.setStyle(sf::Text::Bold);
                            title.setOutlineColor(sf::Color::Black);
                            title.setOutlineThickness(2);
                            title.setPosition(280.f, 30.f);

                            sf::Text modelLabel("Car Model:", font, 24);
                            modelLabel.setFillColor(sf::Color::White);
                            modelLabel.setPosition(100.f, 150.f);

                            sf::Text discountLabel("Discount %:", font, 24);
                            discountLabel.setFillColor(sf::Color::White);
                            discountLabel.setPosition(100.f, 250.f);

                            sf::RectangleShape modelInput(sf::Vector2f(500.f, 40.f));
                            modelInput.setFillColor(sf::Color::White);
                            modelInput.setPosition(300.f, 150.f);

                            sf::RectangleShape discountInput(sf::Vector2f(500.f, 40.f));
                            discountInput.setFillColor(sf::Color::White);
                            discountInput.setPosition(300.f, 250.f);

                            sf::RectangleShape submitButton(sf::Vector2f(200.f, 50.f));
                            submitButton.setFillColor(sf::Color(100, 149, 237));
                            submitButton.setPosition(350.f, 350.f);

                            sf::Text submitText("Apply", font, 24);
                            submitText.setFillColor(sf::Color::White);
                            submitText.setPosition(420.f, 360.f);

                            sf::Text message("", font, 20);
                            message.setFillColor(sf::Color::Green);
                            message.setPosition(100.f, 450.f);

                            string modelInputText = "", discountInputText = "";
                            bool isModelActive = true;

                            while (window.isOpen()) {
                                sf::Event event;
                                while (window.pollEvent(event)) {
                                    if (event.type == sf::Event::Closed) window.close();

                                    if (event.type == sf::Event::MouseButtonPressed) {
                                        if (modelInput.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                                            isModelActive = true;
                                        }
                                        else if (discountInput.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                                            isModelActive = false;
                                        }
                                        else if (submitButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                                            try {
                                                float discount = stof(discountInputText);
                                                bool found = false;
                                                for (int i = 0; i < carCount; i++) {
                                                    if (inventory[i]->getmodel() == modelInputText) {
                                                        float newPrice = inventory[i]->getprice() * (1 - discount / 100);
                                                        inventory[i]->setPrice(newPrice);
                                                        std::ostringstream ss;
                                                        ss << "Discount applied. New price: $" << newPrice;
                                                        message.setFillColor(sf::Color::Green);
                                                        message.setString(ss.str());
                                                        found = true;
                                                        break;
                                                    }
                                                }
                                                if (!found) {
                                                    message.setFillColor(sf::Color::Red);
                                                    message.setString("Car model not found!");
                                                }
                                            }
                                            catch (...) {
                                                message.setFillColor(sf::Color::Red);
                                                message.setString("Invalid discount value!");
                                            }
                                        }
                                    }

                                    if (event.type == sf::Event::TextEntered) {
                                        if (isModelActive) {
                                            if (event.text.unicode == '\b' && !modelInputText.empty()) {
                                                modelInputText.pop_back();
                                            }
                                            else if (event.text.unicode < 128) {
                                                modelInputText += static_cast<char>(event.text.unicode);
                                            }
                                        }
                                        else {
                                            if (event.text.unicode == '\b' && !discountInputText.empty()) {
                                                discountInputText.pop_back();
                                            }
                                            else if (isdigit(event.text.unicode) || event.text.unicode == '.') {
                                                discountInputText += static_cast<char>(event.text.unicode);
                                            }
                                        }
                                    }
                                }

                                window.clear();
                                window.draw(background);
                                window.draw(title);
                                window.draw(modelLabel);
                                window.draw(discountLabel);
                                window.draw(modelInput);
                                window.draw(discountInput);

                                sf::Text modelText(modelInputText, font, 20);
                                modelText.setFillColor(sf::Color::Black);
                                modelText.setPosition(310.f, 160.f);
                                window.draw(modelText);

                                sf::Text discountText(discountInputText, font, 20);
                                discountText.setFillColor(sf::Color::Black);
                                discountText.setPosition(310.f, 260.f);
                                window.draw(discountText);

                                window.draw(submitButton);
                                window.draw(submitText);
                                window.draw(message);
                                window.display();
                            }
                            break;
                        }


                        case 5: { // Notify Low Stock
                            int threshold;
                            cout << "Enter low stock threshold: ";
                            cin >> threshold;
                            notifyLowStock(threshold);
                            break;
                        }
                        case 6: // Generate Sales Report
                            generateSalesReport();
                            break;

                        case 7: // View Feedback
                            viewFeedback();
                            break;


                        case 8: window.close(); break;
                        }
                    }
                }
            }
        }

        // Hover effect
        for (int i = 0; i < 9; ++i) {
            if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                buttons[i].setFillColor(sf::Color(100, 149, 237)); // lighter blue
            }
            else {
                buttons[i].setFillColor(i == 8 ? sf::Color(255, 69, 0) : sf::Color(70, 130, 180));
            }
        }

        // Draw
        window.clear(sf::Color(0, 0, 50)); // Dark blue background
        window.draw(title);
        for (int i = 0; i < 9; ++i) {
            window.draw(buttons[i]);
            window.draw(labels[i]);
        }
        window.display();
    }
}




void Employee::checkStock(const string& model) {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Check Stock");

    // Font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!\n";
        return;
    }

    // Title
    sf::Text title("Check Stock", font, 38);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((900 - title.getLocalBounds().width) / 2, 30);

    // Result Box
    sf::RectangleShape resultBox(sf::Vector2f(700, 300));
    resultBox.setFillColor(sf::Color(0, 0, 100, 150));
    resultBox.setOutlineColor(sf::Color(70, 130, 180));
    resultBox.setOutlineThickness(3);
    resultBox.setPosition(100, 150);

    // Result Text
    sf::Text resultText("", font, 24);
    resultText.setFillColor(sf::Color::White);
    resultText.setPosition(120, 170);

    bool found = false;
    for (int i = 0; i < carCount; ++i) {
        if (inventory[i]->getmodel() == model) {
            resultText.setString(
                "Car Found:\n\nModel: " + inventory[i]->getmodel() +
                "\nStock: " + std::to_string(inventory[i]->getStock())
            );
            resultText.setFillColor(sf::Color(0, 255, 0));
            found = true;
            break;
        }
    }

    if (!found) {
        resultText.setString("Car model '" + model + "' not found in inventory.");
        resultText.setFillColor(sf::Color(255, 0, 0));
    }

    // Main loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color(0, 0, 50)); // Matching background
        window.draw(title);
        window.draw(resultBox);
        window.draw(resultText);
        window.display();
    }
}






// Initialize the cars array
void Employee::initializeCars() {
    // Clear existing cars (if dynamically allocated previously)
    for (int i = 0; i < carCount; i++) {
        delete inventory[i];
        inventory[i] = nullptr;
    }

    carCount = 0;

    // Initialize Sedans
    Sedan* sedans = Sedan::getDefaultCars();
    if (!sedans) {
        cerr << "Error: Sedan default cars are not initialized.\n";
        return;
    }
    int sedanCount = Sedan::getDefaultCarsCount();
    for (int i = 0; i < sedanCount; i++) {
        inventory[carCount++] = new Sedan(sedans[i]);
    }

    // Initialize Sports Cars
    Sports* sportsCars = Sports::getDefaultSportsCars();
    if (!sportsCars) {
        cerr << "Error: Sports default cars are not initialized.\n";
        return;
    }
    int sportsCount = Sports::getDefaultSportsCarsCount();
    for (int i = 0; i < sportsCount; i++) {
        inventory[carCount++] = new Sports(sportsCars[i]);
    }

    // Initialize SUVs
    SUV* suvs = SUV::getDefaultSUVs();
    if (!suvs) {
        cerr << "Error: Suv default cars are not initialized.\n";
        return;
    }
    int suvCount = SUV::getDefaultSUVsCount();
    for (int i = 0; i < suvCount; i++) {
        inventory[carCount++] = new SUV(suvs[i]);
    }

    delete[] sedans;
    delete[] sportsCars;
    delete[] suvs;
}





void Employee::updateInventory(const string& model, int newStock, float newPrice,
    const string& fuel, float mileage, const string& color, int st, const string& tyret,
    float paintc, float tyrec, string image, float cost) {

    bool modelFound = false;

    // Search for the car model in the inventory
    for (int i = 0; i < carCount; i++) {
        if (inventory[i]->getmodel() == model) {
            // Update the stock
            if (newStock >= 0) {
                inventory[i]->setStock(newStock);
            }

            // Update the price if newPrice >= 0
            if (newPrice >= 0) {
                inventory[i]->setPrice(newPrice);
            }

            cout << "Inventory updated for model: " << model << endl;
            modelFound = true;
            break;
        }
    }

    // If the model is not found, add it as a new car
    if (!modelFound) {
        cout << "Model not found. Adding as a new car." << endl;

        if (carCount < 100) { // Check for maximum inventory capacity
            inventory[carCount++] = new Car(model, newPrice, fuel, mileage, color, st, tyret, paintc, tyrec, image, cost);
            cout << "Car added to inventory: " << model << endl;
        }
        else {
            cout << "Error: Inventory is full. Cannot add more cars." << endl;
        }
    }
}



void Employee::addCar(string model, float price, string fuel, float mileage, string color, int st,
    string tyret, float paintc, float tyrec, string image, float cost) {

    if (carCount < MAX_CARS) {
        inventory[carCount++] = new Car(model, price, fuel, mileage, color, st, tyret, paintc, tyrec, image, cost);
        cout << "Car added to inventory successfully!\n";
    }
    else {
        cerr << "Error: Inventory is full!\n";
    }
}





void Employee::viewInventory() const {
    if (carCount == 0) {
        sf::RenderWindow noCarWindow(sf::VideoMode(600, 300), "No Cars Available");
        sf::Font font;
        if (!font.loadFromFile("arial.ttf")) return;

        sf::Text message("No cars in inventory.", font, 28);
        message.setFillColor(sf::Color::White);
        message.setPosition(160, 120);

        while (noCarWindow.isOpen()) {
            sf::Event event;
            while (noCarWindow.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    noCarWindow.close();
            }

            noCarWindow.clear(sf::Color(0, 0, 50));
            noCarWindow.draw(message);
            noCarWindow.display();
        }
        return;
    }

    sf::RenderWindow window(sf::VideoMode(900, 600), "Car Inventory");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) return;

    sf::Text title("Available Cars in Inventory", font, 32);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 20);

    sf::Text instructions("Use ↑ ↓ arrows to browse, Esc to exit", font, 16);
    instructions.setFillColor(sf::Color(180, 180, 180));
    instructions.setPosition((900 - instructions.getLocalBounds().width) / 2, 70);

    int currentCarIndex = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up)
                    currentCarIndex = (currentCarIndex > 0) ? currentCarIndex - 1 : carCount - 1;
                else if (event.key.code == sf::Keyboard::Down)
                    currentCarIndex = (currentCarIndex + 1) % carCount;
            }
        }

        window.clear(sf::Color(0, 0, 50));

        Car* car = inventory[currentCarIndex];
        std::ostringstream details;
        details << "Model: " << car->getmodel()
            << "\nPrice: $" << car->getprice()
            << "\nFuel: " << car->getfuel()
            << "\nMileage: " << car->getmileage() << " km/l"
            << "\nColor: " << car->getcolor()
            << "\nStock: " << car->getStock();

        sf::Text carDetails(details.str(), font, 22);
        carDetails.setFillColor(sf::Color::White);
        carDetails.setPosition(80, 130);

        sf::Texture carImageTexture;
        if (carImageTexture.loadFromFile(car->getimage())) {
            sf::Sprite carImage(carImageTexture);
            carImage.setPosition(580, 140);
            carImage.setScale(0.35f, 0.35f);
            window.draw(carImage);
        }

        window.draw(title);
        window.draw(instructions);
        window.draw(carDetails);
        window.display();
    }
}
void Employee::managePromotions(const string& model, float discountPercentage) {
    for (int i = 0; i < carCount; i++) {
        if (inventory[i]->getmodel() == model) {
            float originalPrice = inventory[i]->getprice();
            float discountedPrice = originalPrice * (1 - discountPercentage / 100);
            inventory[i]->setPrice(discountedPrice);
            cout << "Discount applied. New price for " << model << " is: $" << discountedPrice << endl;
            return;
        }
    }
    cout << "Car not found in inventory.\n";
}


void Employee::notifyLowStock(int threshold) const {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Stock Alert");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Error loading font\n";
        return;
    }

    // Background color (dark blue)
    sf::Color backgroundColor(0, 0, 50);

    // Title
    sf::Text title("Low Stock Alerts", font, 36);
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 20.f);

    // Exit Button
    sf::RectangleShape exitButton(sf::Vector2f(150.f, 50.f));
    exitButton.setFillColor(sf::Color(200, 50, 50)); // Red
    exitButton.setOutlineThickness(2.f);
    exitButton.setOutlineColor(sf::Color::White);
    exitButton.setPosition(375.f, 520.f);

    sf::Text exitText("Close", font, 20);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(
        exitButton.getPosition().x + (exitButton.getSize().x - exitText.getLocalBounds().width) / 2,
        exitButton.getPosition().y + (exitButton.getSize().y - exitText.getLocalBounds().height) / 2 - 5
    );

    // No stock alert message (if applicable)
    sf::Text noAlertMessage("All cars are sufficiently stocked.", font, 24);
    noAlertMessage.setFillColor(sf::Color::White);
    noAlertMessage.setPosition((window.getSize().x - noAlertMessage.getLocalBounds().width) / 2, 300.f);

    // Card container
    sf::RectangleShape carCards[MAX_CARS];
    sf::Text carTexts[MAX_CARS];

    // Create cards for low-stock cars
    int xStart = 80, yStart = 100, cardWidth = 220, cardHeight = 120, xSpacing = 30, ySpacing = 30;
    int x = xStart, y = yStart;

    int carCardCount = 0;

    for (int i = 0; i < carCount; i++) {
        if (inventory[i]->getStock() <= threshold && carCardCount < MAX_CARS) {
            sf::RectangleShape card(sf::Vector2f(cardWidth, cardHeight));
            card.setFillColor(sf::Color(30, 30, 60)); // Slightly lighter dark blue card
            card.setOutlineThickness(2.f);
            card.setOutlineColor(sf::Color::White);
            card.setPosition(x, y);

            std::string carInfo = inventory[i]->getmodel() + "\nStock: " + std::to_string(inventory[i]->getStock());
            sf::Text carText(carInfo, font, 18);
            carText.setFillColor(sf::Color::White);
            carText.setPosition(x + 10.f, y + 10.f);

            carCards[carCardCount] = card;
            carTexts[carCardCount] = carText;

            carCardCount++;

            x += cardWidth + xSpacing;
            if (x + cardWidth > window.getSize().x) {
                x = xStart;
                y += cardHeight + ySpacing;
            }
        }
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (exitButton.getGlobalBounds().contains(window.mapPixelToCoords(mousePos))) {
                    window.close();
                }
            }
        }

        // Render UI
        window.clear(backgroundColor);
        window.draw(title);

        if (carCardCount == 0) {
            window.draw(noAlertMessage);
        }
        else {
            for (int i = 0; i < carCardCount; ++i) {
                window.draw(carCards[i]);
                window.draw(carTexts[i]);
            }
        }

        window.draw(exitButton);
        window.draw(exitText);
        window.display();
    }
}




void Employee::generateSalesReport() {
    std::ifstream file("sales.txt");
    if (!file.is_open()) {
        std::cout << "Error: Could not open sales file." << std::endl;
        return;
    }

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Error loading font\n";
        return;
    }

    // Read sales data
    std::string salesData[100];
    int lineCount = 0;
    std::string line;
    while (getline(file, line) && lineCount < 100) {
        salesData[lineCount++] = line;
    }
    file.close();

    sf::RenderWindow window(sf::VideoMode(900, 600), "Sales Report");

    // Dark blue background (same as viewInventory)
    sf::Color backgroundColor(0, 0, 50);

    sf::Text title("Sales Report", font, 36);
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 20.f);

    sf::Text salesTexts[100];
    for (int i = 0; i < lineCount; i++) {
        salesTexts[i].setFont(font);
        salesTexts[i].setString(salesData[i]);
        salesTexts[i].setCharacterSize(20);
        salesTexts[i].setFillColor(sf::Color::White);
        salesTexts[i].setPosition(50.f, 100.f + (i * 30.f));
    }

    float scrollOffset = 0.f;
    float maxScroll = std::max(0.f, lineCount * 30.f - 400.f);

    sf::RectangleShape exitButton(sf::Vector2f(150.f, 50.f));
    exitButton.setFillColor(sf::Color(200, 50, 50)); // red exit button
    exitButton.setOutlineThickness(2.f);
    exitButton.setOutlineColor(sf::Color::White);
    exitButton.setPosition(375.f, 520.f);

    sf::Text exitText("Close", font, 24);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(
        exitButton.getPosition().x + (exitButton.getSize().x - exitText.getLocalBounds().width) / 2,
        exitButton.getPosition().y + (exitButton.getSize().y - exitText.getLocalBounds().height) / 2 - 5
    );

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseWheelScrolled) {
                if (event.mouseWheelScroll.delta > 0)
                    scrollOffset = std::max(0.f, scrollOffset - 30.f);
                else
                    scrollOffset = std::min(maxScroll, scrollOffset + 30.f);
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (exitButton.getGlobalBounds().contains(window.mapPixelToCoords(mousePos))) {
                    window.close();
                }
            }
        }

        // Use the same dark blue background color
        window.clear(backgroundColor);
        window.draw(title);

        for (int i = 0; i < lineCount; i++) {
            sf::Text temp = salesTexts[i];
            temp.move(0, -scrollOffset);
            if (temp.getPosition().y > 100.f && temp.getPosition().y < 560.f)
                window.draw(temp);
        }

        window.draw(exitButton);
        window.draw(exitText);
        window.display();
    }
}



void Employee::viewFeedback() {
    std::ifstream file("feedback.txt");
    if (!file.is_open()) {
        std::cout << "Error: Could not open feedback file." << std::endl;
        return;
    }

    sf::RenderWindow window(sf::VideoMode(900, 600), "Customer Feedback");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return;
    }

    // Title text
    sf::Text titleText("Customer Feedback", font, 36);
    titleText.setFillColor(sf::Color::Cyan);
    titleText.setStyle(sf::Text::Bold);
    titleText.setOutlineColor(sf::Color::Black);
    titleText.setOutlineThickness(2);
    titleText.setPosition(250, 20);

    // Feedback container box
    sf::RectangleShape feedbackBox(sf::Vector2f(800, 400));
    feedbackBox.setFillColor(sf::Color(255, 255, 255, 220)); // semi-transparent white
    feedbackBox.setPosition(50, 100);

    // Read feedback file content
    std::string line, fullFeedback;
    while (getline(file, line)) {
        fullFeedback += line + "\n";
    }

    sf::Text feedbackText(fullFeedback, font, 20);
    feedbackText.setFillColor(sf::Color(50, 50, 50)); // dark gray
    feedbackText.setPosition(65, 115);

    // Back to dashboard button
    sf::RectangleShape backButton(sf::Vector2f(250, 50));
    backButton.setFillColor(sf::Color(70, 130, 180)); // steel blue
    backButton.setPosition(325, 520);
    backButton.setOutlineColor(sf::Color::White);
    backButton.setOutlineThickness(2);

    sf::Text backText("Back to Dashboard", font, 20);
    backText.setFillColor(sf::Color::White);
    backText.setPosition(
        backButton.getPosition().x + (backButton.getSize().x - backText.getLocalBounds().width) / 2,
        backButton.getPosition().y + (backButton.getSize().y - backText.getLocalBounds().height) / 2 - 5
    );

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed &&
                backButton.getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
                window.close();
            }
        }

        // Consistent dark blue background
        window.clear(sf::Color(0, 0, 50));
        window.draw(titleText);
        window.draw(feedbackBox);
        window.draw(feedbackText);
        window.draw(backButton);
        window.draw(backText);
        window.display();
    }

    file.close();
}



Employee::~Employee() {
    for (int i = 0; i < carCount; i++) {
        delete inventory[i];
    }
}




