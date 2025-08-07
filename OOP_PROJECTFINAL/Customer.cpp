#include "Customer.h"
#include "LoginSystem.h"
#include "Car.h" 
#include "Sports.h"
#include "SUV.h"
#include "Sedan.h"
#include "Feedback.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <sstream>
using namespace std;

Customer::~Customer() {
    for (int i = 0; i < carCount; i++) {
        delete cars[i];
    }
}

void Customer::initializeCars() {
    for (int i = 0; i < carCount; i++) {
        delete cars[i];
        cars[i] = nullptr;
    }
    carCount = 0;

    Sedan* sedans = Sedan::getDefaultCars();
    if (!sedans) {
        cout << "Error: Sedan default cars are not initialized.\n";
        return;
    }
    int sedanCount = Sedan::getDefaultCarsCount();
    for (int i = 0; i < sedanCount; i++) {
        cars[carCount++] = new Sedan(sedans[i]);
    }

    Sports* sportsCars = Sports::getDefaultSportsCars();
    if (!sportsCars) {
        cout << "Error: Sedan default cars are not initialized.\n";
        return;
    }
    int sportsCount = Sports::getDefaultSportsCarsCount();
    for (int i = 0; i < sportsCount; i++) {
        cars[carCount++] = new Sports(sportsCars[i]);
    }

    SUV* suvs = SUV::getDefaultSUVs();
    if (!suvs) {
        cout << "Error: Sedan default cars are not initialized.\n";
        return;
    }
    int suvCount = SUV::getDefaultSUVsCount();
    for (int i = 0; i < suvCount; i++) {
        cars[carCount++] = new SUV(suvs[i]);
    }

    delete[] sedans;
    delete[] sportsCars;
    delete[] suvs;
}

void Customer::displayDashboard() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Customer Dashboard");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Error loading font!" << endl;
    }

    sf::RectangleShape buttons[8];
    sf::Text labels[8];
    float buttonWidth = 300.0f;
    float buttonHeight = 60.0f;

    // Button styles
    for (int i = 0; i < 8; ++i) {
        buttons[i].setSize(sf::Vector2f(buttonWidth, buttonHeight));
        buttons[i].setFillColor(sf::Color(70, 130, 180)); // steel blue
        buttons[i].setOutlineColor(sf::Color::White);
        buttons[i].setOutlineThickness(2);

        labels[i].setFont(font);
        labels[i].setCharacterSize(20);
        labels[i].setFillColor(sf::Color::White);
    }

    // Button positions (two columns)
    float leftColumnX = 100, rightColumnX = 500, buttonStartY = 120, buttonSpacing = 70;
    for (int i = 0; i < 4; ++i) buttons[i].setPosition(leftColumnX, buttonStartY + i * buttonSpacing);
    for (int i = 4; i < 8; ++i) buttons[i].setPosition(rightColumnX, buttonStartY + (i - 4) * buttonSpacing);

    buttons[7].setFillColor(sf::Color(255, 69, 0));  // Bright red for logout
    labels[7].setFillColor(sf::Color::White);

    // Button labels
    std::string labelTexts[] = {
        "View All Cars", "Search Car by Model", "Search by Category",
        "Search by Price Range", "Customize Car", "Provide Feedback",
        "Pay in Installments", "Logout"
    };

    for (int i = 0; i < 8; ++i) {
        labels[i].setString(labelTexts[i]);
        labels[i].setPosition(
            buttons[i].getPosition().x + (buttonWidth - labels[i].getLocalBounds().width) / 2,
            buttons[i].getPosition().y + (buttonHeight - labels[i].getLocalBounds().height) / 2 - 5
        );
    }

    // Title customization
    sf::Text title("Customer Dashboard", font, 40);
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
                for (int i = 0; i < 8; ++i) {
                    if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                        switch (i) {
                        case 0: viewCars(); break;
                        case 1: searchCarsByModel(window); break;
                        case 2: searchCarsByCategory(); break;
                        case 3: searchCarsByPriceRange(window); break;
                        case 4: customizeCar(window); break;
                        case 5: provideFeedback(); break;
                        case 6: payInInstallments(window); break;
                        case 7: cout << "Logging out...\n"; window.close(); break;
                        }
                    }
                }
            }
        }

        // Hover effect
        for (int i = 0; i < 8; ++i) {
            if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                buttons[i].setFillColor(sf::Color(100, 149, 237)); // lighter blue
            }
            else {
                buttons[i].setFillColor(i == 7 ? sf::Color(255, 69, 0) : sf::Color(70, 130, 180));
            }
        }

        // Draw
        window.clear(sf::Color(0, 0, 50)); // Dark blue background
        window.draw(title);
        for (int i = 0; i < 8; ++i) {
            window.draw(buttons[i]);
            window.draw(labels[i]);
        }
        window.display();
    }
}


void Customer::viewCars() {
    if (carCount == 0) {
        sf::RenderWindow noCarWindow(sf::VideoMode(900, 600), "No Cars Available");
        sf::Font font;
        if (!font.loadFromFile("arial.ttf")) {
            cout << "Error loading font!\n";
            return;
        }

        sf::Text message("No cars available at the moment.", font, 30);
        message.setFillColor(sf::Color::White);
        message.setPosition(
            (noCarWindow.getSize().x - message.getLocalBounds().width) / 2,
            (noCarWindow.getSize().y - message.getLocalBounds().height) / 2
        );

        while (noCarWindow.isOpen()) {
            sf::Event event;
            while (noCarWindow.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    noCarWindow.close();
                }
            }

            noCarWindow.clear(sf::Color(0, 0, 50));
            noCarWindow.draw(message);
            noCarWindow.display();
        }
        return;
    }

    sf::RenderWindow window(sf::VideoMode(900, 600), "Available Cars");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!\n";
        return;
    }

    // Title
    sf::Text title("Available Cars in Inventory", font, 36);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 20);

    // Instructions
    sf::Text instructions("Use Arrow Keys to Scroll | Press Esc to Exit", font, 16);
    instructions.setFillColor(sf::Color::White);
    instructions.setPosition((window.getSize().x - instructions.getLocalBounds().width) / 2, 70);

    int currentCarIndex = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                window.close();
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up)
                    currentCarIndex = (currentCarIndex > 0) ? currentCarIndex - 1 : carCount - 1;
                else if (event.key.code == sf::Keyboard::Down)
                    currentCarIndex = (currentCarIndex + 1) % carCount;
            }
        }

        window.clear(sf::Color(0, 0, 50)); // Dashboard-style dark blue

        window.draw(title);
        window.draw(instructions);

        Car* car = cars[currentCarIndex];
        std::ostringstream details;
        details << "Model: " << car->getmodel() << "\n"
            << "Price: $" << car->getprice() << "\n"
            << "Fuel Type: " << car->getfuel() << "\n"
            << "Mileage: " << car->getmileage() << " km/l\n"
            << "Color: " << car->getcolor() << "\n"
            << "Stock: " << car->getStock();

        sf::Text carDetails(details.str(), font, 22);
        carDetails.setFillColor(sf::Color::White);
        carDetails.setPosition(50, 130);
        window.draw(carDetails);

        // Car image
        sf::Texture carImageTexture;
        if (carImageTexture.loadFromFile(car->getimage())) {
            sf::Sprite carImage(carImageTexture);
            carImage.setPosition(580, 130);
            carImage.setScale(0.4f, 0.4f);
            window.draw(carImage);
        }

        window.display();
    }
}


void Customer::searchCarsByModel(sf::RenderWindow& window) {
    sf::RenderWindow searchWindow(sf::VideoMode(900, 600), "Search Car by Model");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!\n";
        return;
    }

    std::string modelInput;
    sf::Text inputText("", font, 24);
    inputText.setFillColor(sf::Color::White);

    sf::RectangleShape inputBox(sf::Vector2f(400.0f, 40.0f));
    inputBox.setFillColor(sf::Color(30, 30, 30));
    inputBox.setPosition((searchWindow.getSize().x - 400) / 2, 130);
    inputText.setPosition(inputBox.getPosition().x + 10, inputBox.getPosition().y + 5);

    sf::Text prompt("Enter model name:", font, 24);
    prompt.setFillColor(sf::Color::Cyan);
    prompt.setPosition((searchWindow.getSize().x - prompt.getLocalBounds().width) / 2, 70);

    sf::RectangleShape searchButton(sf::Vector2f(200.0f, 40.0f));
    searchButton.setFillColor(sf::Color(70, 130, 180));
    searchButton.setOutlineColor(sf::Color::White);
    searchButton.setOutlineThickness(2);
    searchButton.setPosition((searchWindow.getSize().x - 200.0f) / 2, 200);

    sf::Text searchButtonText("Search", font, 24);
    searchButtonText.setFillColor(sf::Color::White);
    searchButtonText.setPosition(
        searchButton.getPosition().x + (200 - searchButtonText.getLocalBounds().width) / 2,
        searchButton.getPosition().y + (40 - searchButtonText.getLocalBounds().height) / 2 - 5
    );

    sf::Text notFoundText("", font, 24);
    notFoundText.setFillColor(sf::Color::Red);
    notFoundText.setPosition((searchWindow.getSize().x - 400) / 2, 260);

    while (searchWindow.isOpen()) {
        sf::Event event;
        while (searchWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                searchWindow.close();
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode < 128) {
                    char ch = static_cast<char>(event.text.unicode);
                    if (ch == '\b' && !modelInput.empty()) {
                        modelInput.pop_back();
                    }
                    else if (ch != '\b') {
                        modelInput += ch;
                    }
                    inputText.setString(modelInput);
                }
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (searchButton.getGlobalBounds().contains(sf::Vector2f(sf::Mouse::getPosition(searchWindow)))) {
                    bool found = false;
                    for (int i = 0; i < carCount; ++i) {
                        if (cars[i] && cars[i]->getmodel() == modelInput) {
                            found = true;
                            std::ostringstream details;
                            details << "Car Details:\n"
                                << "Model: " << cars[i]->getmodel() << "\n"
                                << "Price: $" << cars[i]->getprice() << "\n"
                                << "Fuel Type: " << cars[i]->getfuel() << "\n"
                                << "Mileage: " << cars[i]->getmileage() << " km/l\n"
                                << "Color: " << cars[i]->getcolor() << "\n"
                                << "Stock: " << cars[i]->getStock() << "\n";

                            sf::Text carDetailText(details.str(), font, 20);
                            carDetailText.setFillColor(sf::Color::White);
                            carDetailText.setPosition(100, 300);

                            sf::Texture carImageTexture;
                            sf::Sprite carImage;
                            if (carImageTexture.loadFromFile(cars[i]->getimage())) {
                                carImage.setTexture(carImageTexture);
                                carImage.setPosition(550, 300);
                                carImage.setScale(0.4f, 0.4f);
                            }

                            sf::Text purchasePrompt("Press Enter to finalize purchase | Press Esc to exit", font, 16);
                            purchasePrompt.setFillColor(sf::Color::Cyan);
                            purchasePrompt.setPosition((searchWindow.getSize().x - purchasePrompt.getLocalBounds().width) / 2, 500);

                            while (searchWindow.isOpen()) {
                                sf::Event e;
                                while (searchWindow.pollEvent(e)) {
                                    if (e.type == sf::Event::Closed ||
                                        (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)) {
                                        searchWindow.close();
                                    }
                                    if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Enter) {
                                        finalizePurchase(modelInput);
                                        searchWindow.close();
                                    }
                                }
                                searchWindow.clear(sf::Color(0, 0, 50));
                                searchWindow.draw(carDetailText);
                                searchWindow.draw(carImage);
                                searchWindow.draw(purchasePrompt);
                                searchWindow.display();
                            }
                            return;
                        }
                    }
                    if (!found) {
                        notFoundText.setString("Car with the model '" + modelInput + "' not found.");
                    }
                }
            }
        }

        // Hover effect for button
        if (searchButton.getGlobalBounds().contains(sf::Vector2f(sf::Mouse::getPosition(searchWindow)))) {
            searchButton.setFillColor(sf::Color(100, 149, 237));
        }
        else {
            searchButton.setFillColor(sf::Color(70, 130, 180));
        }

        searchWindow.clear(sf::Color(0, 0, 50));
        searchWindow.draw(prompt);
        searchWindow.draw(inputBox);
        searchWindow.draw(inputText);
        searchWindow.draw(searchButton);
        searchWindow.draw(searchButtonText);
        if (!notFoundText.getString().isEmpty()) {
            searchWindow.draw(notFoundText);
        }
        searchWindow.display();
    }
}

void Customer::searchCarsByCategory() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Search Cars by Category");

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
    }

    sf::Text title("Select a Category", font, 36);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 40);

    sf::RectangleShape buttons[4];
    sf::Text labels[4];
    std::string categoryTexts[] = { "Sedan", "SUV", "Sports", "Exit" };
    float buttonWidth = 300.0f, buttonHeight = 60.0f;
    float startX = (window.getSize().x - buttonWidth) / 2;
    float startY = 140.0f, spacing = 80.0f;

    for (int i = 0; i < 4; ++i) {
        buttons[i].setSize(sf::Vector2f(buttonWidth, buttonHeight));
        buttons[i].setPosition(startX, startY + i * spacing);
        buttons[i].setFillColor(i == 3 ? sf::Color(255, 69, 0) : sf::Color(70, 130, 180));
        buttons[i].setOutlineColor(sf::Color::White);
        buttons[i].setOutlineThickness(2);

        labels[i].setFont(font);
        labels[i].setString(categoryTexts[i]);
        labels[i].setCharacterSize(24);
        labels[i].setFillColor(sf::Color::White);
        float textX = buttons[i].getPosition().x + (buttonWidth - labels[i].getLocalBounds().width) / 2;
        float textY = buttons[i].getPosition().y + (buttonHeight - labels[i].getLocalBounds().height) / 2 - 5;
        labels[i].setPosition(textX, textY);
    }

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                for (int i = 0; i < 4; ++i) {
                    if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                        if (i == 3) {
                            window.close();
                            return;
                        }
                        else {
                            window.close();
                            displayCarsByTypeInGraphics(categoryTexts[i]);
                            return;
                        }
                    }
                }
            }
        }

        for (int i = 0; i < 4; ++i) {
            if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                buttons[i].setFillColor(i == 3 ? sf::Color(255, 99, 71) : sf::Color(100, 149, 237));
            }
            else {
                buttons[i].setFillColor(i == 3 ? sf::Color(255, 69, 0) : sf::Color(70, 130, 180));
            }
        }

        window.clear(sf::Color(0, 0, 50));
        window.draw(title);
        for (int i = 0; i < 4; ++i) {
            window.draw(buttons[i]);
            window.draw(labels[i]);
        }
        window.display();
    }
}

void Customer::displayCarsByTypeInGraphics(const std::string& category) {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Cars in " + category + " Category");

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return;
    }

    sf::Text title("Cars in " + category + " Category", font, 30);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 30);

    int currentCarIndex = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                window.close();
                return;
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up) {
                    currentCarIndex = (currentCarIndex > 0) ? currentCarIndex - 1 : carCount - 1;
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    currentCarIndex = (currentCarIndex + 1) % carCount;
                }
            }
        }

        window.clear(sf::Color(0, 0, 50));

        if (Car* car = dynamic_cast<Car*>(cars[currentCarIndex])) {
            std::ostringstream details;
            details << "Model: " << car->getmodel() << "\n"
                << "Price: $" << car->getprice() << "\n"
                << "Fuel Type: " << car->getfuel() << "\n"
                << "Mileage: " << car->getmileage() << " km/l\n"
                << "Color: " << car->getcolor() << "\n"
                << "Stock: " << car->getStock() << "\n";

            sf::Text carDetailText(details.str(), font, 20);
            carDetailText.setFillColor(sf::Color::White);
            carDetailText.setPosition(50, 120);

            sf::Texture carImageTexture;
            sf::Sprite carImage;
            if (carImageTexture.loadFromFile(car->getimage())) {
                carImage.setTexture(carImageTexture);
                carImage.setPosition(550, 120);
                carImage.setScale(0.4f, 0.4f);
                window.draw(carImage);
            }
            else {
                std::cerr << "Error loading car image for " << car->getmodel() << "\n";
            }

            window.draw(carDetailText);
        }

        window.draw(title);
        window.display();
    }
}


void Customer::customizeCar(sf::RenderWindow& window) {
    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Error loading font!\n";
        return;
    }

    // Function to display a window for text input
    auto getInputText = [&](const std::string& prompt) -> std::string {
        sf::RenderWindow inputWindow(sf::VideoMode(900, 600), "Input");
        inputWindow.clear(sf::Color(10, 10, 30));

        sf::Text label(prompt, font, 26);
        label.setFillColor(sf::Color::Cyan);
        label.setPosition(50, 150);

        sf::Text inputText("", font, 24);
        inputText.setFillColor(sf::Color::White);
        inputText.setPosition(50, 250);

        std::string userInput;
        while (inputWindow.isOpen()) {
            sf::Event event;
            while (inputWindow.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    inputWindow.close();
                }
                else if (event.type == sf::Event::TextEntered) {
                    if (event.text.unicode == '\b' && !userInput.empty()) {
                        userInput.pop_back();
                    }
                    else if (event.text.unicode == '\r') {
                        inputWindow.close();
                    }
                    else if (event.text.unicode >= 32 && event.text.unicode <= 126) {
                        userInput += static_cast<char>(event.text.unicode);
                    }
                }
            }
            inputText.setString(userInput);

            inputWindow.clear(sf::Color(10, 10, 30));
            inputWindow.draw(label);
            inputWindow.draw(inputText);
            inputWindow.display();
        }
        return userInput;
        };

    // Get the model name
    std::string modelInput = getInputText("Enter model name to customize:");
    Car* selectedCar = nullptr;
    for (int i = 0; i < carCount; ++i) {
        if (cars[i]->getmodel() == modelInput) {
            selectedCar = cars[i];
            break;
        }
    }

    if (!selectedCar) {
        std::cerr << "Car with model " << modelInput << " not found.\n";
        return;
    }

    auto displayOptions = [&](const std::string& title, const char* options[], int optionCount) -> int {
        sf::RenderWindow optionsWindow(sf::VideoMode(900, 600), title);
        optionsWindow.clear(sf::Color(10, 10, 30));

        sf::Text titleText(title, font, 30);
        titleText.setFillColor(sf::Color::Cyan);
        titleText.setPosition(50, 30);

        sf::RectangleShape buttons[10];
        sf::Text labels[10];

        float buttonWidth = 700.f, buttonHeight = 50.f;
        float startY = 100.f, spacing = 20.f;
        for (int i = 0; i < optionCount; ++i) {
            buttons[i].setSize(sf::Vector2f(buttonWidth, buttonHeight));
            buttons[i].setFillColor(sf::Color(200, 200, 200));
            buttons[i].setOutlineThickness(2.f);
            buttons[i].setOutlineColor(sf::Color::White);
            buttons[i].setPosition(100.f, startY + i * (buttonHeight + spacing));

            labels[i].setFont(font);
            labels[i].setString(options[i]);
            labels[i].setCharacterSize(24);
            labels[i].setFillColor(sf::Color::Black);
            labels[i].setPosition(
                buttons[i].getPosition().x + 20,
                buttons[i].getPosition().y + 10
            );
        }

        int selectedIndex = -1;
        while (optionsWindow.isOpen()) {
            sf::Event event;
            while (optionsWindow.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    optionsWindow.close();
                }
                else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2i mousePos = sf::Mouse::getPosition(optionsWindow);
                    for (int i = 0; i < optionCount; ++i) {
                        if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                            selectedIndex = i;
                            optionsWindow.close();
                            break;
                        }
                    }
                }
            }

            optionsWindow.clear(sf::Color(10, 10, 30));
            optionsWindow.draw(titleText);
            for (int i = 0; i < optionCount; ++i) {
                optionsWindow.draw(buttons[i]);
                optionsWindow.draw(labels[i]);
            }
            optionsWindow.display();
        }
        return selectedIndex;
        };

    // Customization menu
    while (true) {
        const char* mainOptions[] = { "Change Color", "Change Tire Type", "View Customization Summary", "Exit" };
        int option = displayOptions("Customization Menu", mainOptions, 4);

        if (option == 0) {
            const char* colors[] = { "Red", "Blue", "Black", "White", "Silver" };
            int colorChoice = displayOptions("Choose a Color", colors, 5);
            if (colorChoice >= 0) {
                selectedCar->setcolor(colors[colorChoice]);
                std::cout << "Color changed to " << colors[colorChoice] << "\n";
            }
        }
        else if (option == 1) {
            const char* tireTypes[] = { "All-Season", "Performance", "Off-Road", "Winter", "Touring" };
            int tireChoice = displayOptions("Choose Tire Type", tireTypes, 5);
            if (tireChoice >= 0) {
                selectedCar->setTyreType(tireTypes[tireChoice]);
                std::cout << "Tire type changed to " << tireTypes[tireChoice] << "\n";
            }
        }
        else if (option == 2) {
            float totalCustomizationCost = selectedCar->getPaintCost() + selectedCar->getTyreCost();
            selectedCar->setPrice(selectedCar->getprice() + totalCustomizationCost);

            sf::RenderWindow summaryWindow(sf::VideoMode(900, 600), "Customization Summary");
            summaryWindow.clear(sf::Color(10, 10, 30));

            sf::Text summaryTitle("Customization Summary", font, 28);
            summaryTitle.setFillColor(sf::Color::Cyan);
            summaryTitle.setPosition(50, 30);

            sf::Text summaryText("", font, 20);
            summaryText.setFillColor(sf::Color::White);
            summaryText.setPosition(50, 90);

            std::stringstream summaryStream;
            if (selectedCar->getPaintCost() > 0 || selectedCar->getTyreCost() > 0) {
                summaryStream << "\nCustomization cost: $" << totalCustomizationCost << "\n";
                summaryStream << "New price: $" << selectedCar->getprice() << "\n";
            }
            else {
                summaryStream << "No customization has been done yet.\n";
            }
            summaryStream << "\n--- Car Info ---\n";
            summaryStream << "Model: " << selectedCar->getmodel() << "\n";
            summaryStream << "Color: " << selectedCar->getcolor() << "\n";
            summaryStream << "Tire Type: " << selectedCar->getTyreType() << "\n";
            summaryStream << "Price: $" << selectedCar->getprice() << "\n";

            summaryText.setString(summaryStream.str());

            sf::RectangleShape finalizeButton(sf::Vector2f(300.f, 50.f));
            finalizeButton.setFillColor(sf::Color::White);
            finalizeButton.setOutlineThickness(2.f);
            finalizeButton.setOutlineColor(sf::Color::Black);
            finalizeButton.setPosition(300.f, 500.f);

            sf::Text finalizeLabel("Finalize Purchase", font, 24);
            finalizeLabel.setFillColor(sf::Color::Black);
            finalizeLabel.setPosition(
                finalizeButton.getPosition().x + (finalizeButton.getSize().x - finalizeLabel.getLocalBounds().width) / 2,
                finalizeButton.getPosition().y + (finalizeButton.getSize().y - finalizeLabel.getLocalBounds().height) / 2 - 5
            );

            bool purchaseFinalized = false;
            while (summaryWindow.isOpen() && !purchaseFinalized) {
                sf::Event event;
                while (summaryWindow.pollEvent(event)) {
                    if (event.type == sf::Event::Closed) {
                        summaryWindow.close();
                    }
                    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                        sf::Vector2i mousePos = sf::Mouse::getPosition(summaryWindow);
                        if (finalizeButton.getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                            finalizePurchase(selectedCar->getmodel());
                            purchaseFinalized = true;
                        }
                    }
                }

                summaryWindow.clear(sf::Color(10, 10, 30));
                summaryWindow.draw(summaryTitle);
                summaryWindow.draw(summaryText);
                summaryWindow.draw(finalizeButton);
                summaryWindow.draw(finalizeLabel);
                summaryWindow.display();
            }
        }
        else if (option == 3) {
            std::cout << "Exiting customization.\n";
            break;
        }
    }
}

void Customer::searchCarsByPriceRange(sf::RenderWindow& mainWindow) {
    // Open a new window for price range input
    sf::RenderWindow inputWindow(sf::VideoMode(900, 600), "Search by Price Range");

    // Font setup
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!\n";
        return;
    }

    // Input variables and UI elements
    std::string minPriceInput, maxPriceInput;
    sf::Text minInputText("", font, 24);
    sf::Text maxInputText("", font, 24);
    minInputText.setFillColor(sf::Color::White);
    minInputText.setPosition(110, 135);
    maxInputText.setFillColor(sf::Color::White);
    maxInputText.setPosition(110, 235);

    sf::RectangleShape minInputBox(sf::Vector2f(400.0f, 40.0f));
    sf::RectangleShape maxInputBox(sf::Vector2f(400.0f, 40.0f));
    minInputBox.setFillColor(sf::Color(50, 70, 100));
    maxInputBox.setFillColor(sf::Color(50, 70, 100));
    minInputBox.setPosition(100, 130);
    maxInputBox.setPosition(100, 230);

    sf::Text minPrompt("Enter minimum price:", font, 24);
    sf::Text maxPrompt("Enter maximum price:", font, 24);
    minPrompt.setFillColor(sf::Color::White);
    minPrompt.setPosition(100, 70);
    maxPrompt.setFillColor(sf::Color::White);
    maxPrompt.setPosition(100, 170);

    sf::RectangleShape searchButton(sf::Vector2f(200.0f, 40.0f));
    searchButton.setFillColor(sf::Color(0, 128, 192));
    searchButton.setPosition(100, 300);

    sf::Text searchButtonText("Search", font, 24);
    searchButtonText.setFillColor(sf::Color::White);
    searchButtonText.setPosition(
        100 + (200.0f - searchButtonText.getLocalBounds().width) / 2,
        300 + (40.0f - searchButtonText.getLocalBounds().height) / 2);

    sf::Text errorText("", font, 24);
    errorText.setFillColor(sf::Color::Red);
    errorText.setPosition(100, 350);

    bool minFieldActive = false, maxFieldActive = false;

    while (inputWindow.isOpen()) {
        sf::Event event;
        while (inputWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                inputWindow.close();
            }

            // Handle mouse clicks for field selection
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePos = inputWindow.mapPixelToCoords(sf::Mouse::getPosition(inputWindow));
                minFieldActive = minInputBox.getGlobalBounds().contains(mousePos);
                maxFieldActive = maxInputBox.getGlobalBounds().contains(mousePos);
            }

            // Handle text input
            if (event.type == sf::Event::TextEntered) {
                char enteredChar = static_cast<char>(event.text.unicode);
                if (enteredChar == '\b') {
                    if (minFieldActive && !minPriceInput.empty()) minPriceInput.pop_back();
                    if (maxFieldActive && !maxPriceInput.empty()) maxPriceInput.pop_back();
                }
                else if (std::isdigit(enteredChar)) {
                    if (minFieldActive) minPriceInput += enteredChar;
                    if (maxFieldActive) maxPriceInput += enteredChar;
                }
                minInputText.setString(minPriceInput);
                maxInputText.setString(maxPriceInput);
            }

            // Handle search button click
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePos = inputWindow.mapPixelToCoords(sf::Mouse::getPosition(inputWindow));
                if (searchButton.getGlobalBounds().contains(mousePos)) {
                    if (minPriceInput.empty() || maxPriceInput.empty()) {
                        errorText.setString("Please enter both minimum and maximum prices.");
                        continue;
                    }

                    float minPrice = std::stof(minPriceInput);
                    float maxPrice = std::stof(maxPriceInput);
                    if (minPrice >= maxPrice) {
                        errorText.setString("Maximum price must be greater than minimum price.");
                        continue;
                    }

                    // Open results window
                    sf::RenderWindow resultsWindow(sf::VideoMode(900, 600), "Search Results");

                    sf::Text title("Cars in Price Range", font, 30);
                    title.setFillColor(sf::Color::White);
                    title.setPosition(200, 20);

                    sf::Text instructions("Use Arrow Keys to Scroll | Press Esc to Exit", font, 16);
                    instructions.setFillColor(sf::Color::White);
                    instructions.setPosition(250, 70);

                    int currentCarIndex = -1;
                    for (int i = 0; i < carCount; i++) {
                        if (cars[i]->getprice() >= minPrice && cars[i]->getprice() <= maxPrice) {
                            currentCarIndex = i;
                            break;
                        }
                    }

                    if (currentCarIndex == -1) {
                        sf::Text noCars("No cars found in the specified price range.", font, 24);
                        noCars.setFillColor(sf::Color::White);
                        noCars.setPosition(100, 200);

                        while (resultsWindow.isOpen()) {
                            sf::Event resultsEvent;
                            while (resultsWindow.pollEvent(resultsEvent)) {
                                if (resultsEvent.type == sf::Event::Closed ||
                                    (resultsEvent.type == sf::Event::KeyPressed && resultsEvent.key.code == sf::Keyboard::Escape)) {
                                    resultsWindow.close();
                                }
                            }
                            resultsWindow.clear(sf::Color(30, 50, 80));
                            resultsWindow.draw(noCars);
                            resultsWindow.display();
                        }
                    }
                    else {
                        while (resultsWindow.isOpen()) {
                            sf::Event resultsEvent;
                            while (resultsWindow.pollEvent(resultsEvent)) {
                                if (resultsEvent.type == sf::Event::Closed ||
                                    (resultsEvent.type == sf::Event::KeyPressed && resultsEvent.key.code == sf::Keyboard::Escape)) {
                                    resultsWindow.close();
                                }
                                if (resultsEvent.type == sf::Event::KeyPressed) {
                                    if (resultsEvent.key.code == sf::Keyboard::Up) {
                                        do {
                                            currentCarIndex = (currentCarIndex > 0) ? currentCarIndex - 1 : carCount - 1;
                                        } while (!(cars[currentCarIndex]->getprice() >= minPrice && cars[currentCarIndex]->getprice() <= maxPrice));
                                    }
                                    else if (resultsEvent.key.code == sf::Keyboard::Down) {
                                        do {
                                            currentCarIndex = (currentCarIndex + 1) % carCount;
                                        } while (!(cars[currentCarIndex]->getprice() >= minPrice && cars[currentCarIndex]->getprice() <= maxPrice));
                                    }
                                }
                            }

                            resultsWindow.clear(sf::Color(30, 50, 80));
                            resultsWindow.draw(title);
                            resultsWindow.draw(instructions);

                            Car* car = cars[currentCarIndex];
                            std::ostringstream details;
                            details << std::left << std::setw(12) << "Model" << ": " << car->getmodel() << "\n"
                                << std::setw(12) << "Price" << ": $" << car->getprice() << "\n"
                                << std::setw(12) << "Fuel Type" << ": " << car->getfuel() << "\n"
                                << std::setw(12) << "Mileage" << ": " << car->getmileage() << " km/l\n"
                                << std::setw(12) << "Color" << ": " << car->getcolor() << "\n"
                                << std::setw(12) << "Stock" << ": " << car->getStock() << "\n";

                            sf::Text carDetails(details.str(), font, 20);
                            carDetails.setFillColor(sf::Color::White);
                            carDetails.setPosition(50, 130);

                            sf::Texture carImageTexture;
                            if (carImageTexture.loadFromFile(car->getimage())) {
                                sf::Sprite carImage(carImageTexture);
                                carImage.setPosition(600, 130);
                                carImage.setScale(0.4f, 0.4f);
                                resultsWindow.draw(carImage);
                            }
                            resultsWindow.draw(carDetails);
                            resultsWindow.display();
                        }
                    }
                }
            }
        }

        // Render the input UI
        inputWindow.clear(sf::Color(30, 50, 80));
        inputWindow.draw(minPrompt);
        inputWindow.draw(minInputBox);
        inputWindow.draw(minInputText);
        inputWindow.draw(maxPrompt);
        inputWindow.draw(maxInputBox);
        inputWindow.draw(maxInputText);
        inputWindow.draw(searchButton);
        inputWindow.draw(searchButtonText);
        if (!errorText.getString().isEmpty()) {
            inputWindow.draw(errorText);
        }
        inputWindow.display();
    }
}

void Customer::finalizePurchase(const string& model) {
    for (int i = 0; i < carCount; i++) {
        if (cars[i]->getmodel() == model && cars[i]->getStock() > 0) {
            int currentStock = cars[i]->getStock();
            cars[i]->setStock(currentStock - 1);

            sf::RenderWindow window(sf::VideoMode(900, 600), "Finalize Purchase");

            // Load font
            sf::Font font;
            if (!font.loadFromFile("Arial.ttf")) {
                cout << "Error loading font\n";
                return;
            }

            sf::Text title("Finalize Your Purchase", font, 32);
            title.setFillColor(sf::Color::Cyan);
            title.setPosition(250, 20);

            // Text fields and input variables
            sf::Text labels[] = {
                sf::Text("Full Name:", font, 20),
                sf::Text("Address:", font, 20),
                sf::Text("Phone Number:", font, 20),
                sf::Text("Email Address:", font, 20),
                sf::Text("Credit Card:", font, 20),
                sf::Text("Driver's License:", font, 20)
            };

            sf::RectangleShape inputBoxes[6];
            sf::Text inputs[6];
            std::string inputStrings[6];
            for (int j = 0; j < 6; j++) {
                labels[j].setFillColor(sf::Color::White);
                labels[j].setPosition(150.f, 80.f + j * 65.f);

                inputBoxes[j].setSize(sf::Vector2f(500.f, 40.f));
                inputBoxes[j].setFillColor(sf::Color::White);
                inputBoxes[j].setOutlineColor(sf::Color::Cyan);
                inputBoxes[j].setOutlineThickness(2);
                inputBoxes[j].setPosition(300.f, 80.f + j * 65.f);

                inputs[j].setFont(font);
                inputs[j].setFillColor(sf::Color::Black);
                inputs[j].setCharacterSize(20);
                inputs[j].setPosition(305.f, 85.f + j * 65.f);
            }

            // Button for finalizing
            sf::RectangleShape finalizeButton(sf::Vector2f(200.f, 50.f));
            finalizeButton.setFillColor(sf::Color(0, 128, 0));
            finalizeButton.setPosition(350.f, 510.f);

            sf::Text finalizeText("Finalize", font, 24);
            finalizeText.setFillColor(sf::Color::White);
            finalizeText.setPosition(395.f, 520.f);

            int activeField = 0;

            while (window.isOpen()) {
                sf::Event event;
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::Closed) {
                        window.close();
                        return;
                    }

                    if (event.type == sf::Event::MouseButtonPressed) {
                        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                        for (int j = 0; j < 6; j++) {
                            if (inputBoxes[j].getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                                activeField = j;
                                break;
                            }
                        }

                        if (finalizeButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                            bool valid = true;
                            for (const auto& str : inputStrings) {
                                if (str.empty()) {
                                    valid = false;
                                    break;
                                }
                            }

                            if (valid) {
                                std::ofstream file("sales.txt", std::ios::app);
                                if (file.is_open()) {
                                    time_t now = time(0);
                                    char date_time[26];
                                    ctime_s(date_time, sizeof(date_time), &now);

                                    file << "Date & Time of Purchase: " << date_time;
                                    file << "Car Purchased: " << cars[i]->getmodel() << "\n";
                                    file << "Price: $" << std::fixed << std::setprecision(2) << cars[i]->getprice() << "\n";
                                    file << "Buyer Name: " << inputStrings[0] << "\n";
                                    file << "Address: " << inputStrings[1] << "\n";
                                    file << "Phone: " << inputStrings[2] << "\n";
                                    file << "Email: " << inputStrings[3] << "\n";
                                    file << "Credit Card: " << inputStrings[4] << "\n";
                                    file << "Driver's License: " << inputStrings[5] << "\n";
                                    file << "Delivery Date: 10 days from " << date_time << "\n";
                                    file << "---------------------------\n";
                                    file.close();
                                }
                                std::cout << "Purchase successful! Delivery in 10 days.\n";
                                window.close();
                            }
                            else {
                                std::cout << "All fields must be filled in!\n";
                            }
                        }
                    }

                    if (event.type == sf::Event::TextEntered) {
                        if (event.text.unicode == '\b' && !inputStrings[activeField].empty()) {
                            inputStrings[activeField].pop_back();
                        }
                        else if (event.text.unicode < 128 && event.text.unicode != '\b') {
                            inputStrings[activeField] += static_cast<char>(event.text.unicode);
                        }
                        inputs[activeField].setString(inputStrings[activeField]);
                    }
                }

                window.clear(sf::Color(0, 0, 50));
                window.draw(title);
                for (int j = 0; j < 6; j++) {
                    window.draw(labels[j]);
                    window.draw(inputBoxes[j]);
                    window.draw(inputs[j]);
                }
                window.draw(finalizeButton);
                window.draw(finalizeText);
                window.display();
            }

            return;
        }
    }
    std::cout << "Car not available for purchase.\n";
}

void Customer::provideFeedback() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Provide Feedback");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        cout << "Error loading font\n";
        return;
    }

    // Title
    sf::Text title("We value your feedback", font, 30);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 30);

    // Labels and input fields
    sf::Text labels[] = {
        sf::Text("Name:", font, 20),
        sf::Text("Rating (1-5):", font, 20),
        sf::Text("Feedback:", font, 20)
    };

    sf::RectangleShape inputBoxes[3];
    sf::Text inputs[3];
    std::string inputStrings[3];
    for (int i = 0; i < 3; i++) {
        labels[i].setFillColor(sf::Color::White);
        labels[i].setPosition(100.f, 120.f + i * 100.f);

        inputBoxes[i].setSize(sf::Vector2f(500.f, 40.f));
        inputBoxes[i].setFillColor(sf::Color::White);
        inputBoxes[i].setOutlineColor(sf::Color::Cyan);
        inputBoxes[i].setOutlineThickness(2);
        inputBoxes[i].setPosition(250.f, 120.f + i * 100.f);

        inputs[i].setFont(font);
        inputs[i].setFillColor(sf::Color::Black);
        inputs[i].setCharacterSize(20);
        inputs[i].setPosition(255.f, 125.f + i * 100.f);
    }

    // Button
    sf::RectangleShape submitButton(sf::Vector2f(200.f, 50.f));
    submitButton.setFillColor(sf::Color(0, 128, 0));
    submitButton.setPosition((window.getSize().x - 200) / 2.f, 450.f);

    sf::Text submitText("Submit", font, 24);
    submitText.setFillColor(sf::Color::White);
    submitText.setPosition(submitButton.getPosition().x + (200 - submitText.getLocalBounds().width) / 2,
        submitButton.getPosition().y + 10);

    int activeField = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                for (int i = 0; i < 3; i++) {
                    if (inputBoxes[i].getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
                        activeField = i;
                        break;
                    }
                }

                if (submitButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
                    if (inputStrings[0].empty() || inputStrings[1].empty() || inputStrings[2].empty()) {
                        std::cerr << "All fields must be filled!\n";
                    }
                    else {
                        int rating = std::stoi(inputStrings[1]);
                        if (rating < 1 || rating > 5) {
                            std::cerr << "Rating must be between 1 and 5!\n";
                        }
                        else {
                            Feedback fb(inputStrings[0], rating, inputStrings[2]);
                            fb.saveFeedback();
                            window.close();
                            std::cout << "Feedback submitted successfully!\n";
                        }
                    }
                }
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == '\b' && !inputStrings[activeField].empty()) {
                    inputStrings[activeField].pop_back();
                }
                else if (event.text.unicode < 128 && event.text.unicode != '\b') {
                    inputStrings[activeField] += static_cast<char>(event.text.unicode);
                }
                inputs[activeField].setString(inputStrings[activeField]);
            }
        }

        window.clear(sf::Color(0, 0, 50));
        window.draw(title);
        for (int i = 0; i < 3; i++) {
            window.draw(labels[i]);
            window.draw(inputBoxes[i]);
            window.draw(inputs[i]);
        }
        window.draw(submitButton);
        window.draw(submitText);
        window.display();
    }
}

void Customer::payInInstallments(sf::RenderWindow& window) {
    sf::RenderWindow installmentWindow(sf::VideoMode(900, 600), "Pay in Installments");

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font\n";
        return;
    }

    sf::Text title("Installment Payment", font, 36);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((900 - title.getLocalBounds().width) / 2, 30);

    sf::Text labels[3];
    sf::RectangleShape inputBoxes[3];
    sf::Text inputs[3];
    std::string inputStrings[3];

    std::string labelTexts[] = { "Car Model:", "Down Payment (%):", "Duration (Months):" };

    for (int i = 0; i < 3; ++i) {
        labels[i].setFont(font);
        labels[i].setString(labelTexts[i]);
        labels[i].setCharacterSize(20);
        labels[i].setFillColor(sf::Color::White);
        labels[i].setPosition(100, 120 + i * 80);

        inputBoxes[i].setSize(sf::Vector2f(400.f, 40.f));
        inputBoxes[i].setFillColor(sf::Color::White);
        inputBoxes[i].setOutlineThickness(2);
        inputBoxes[i].setOutlineColor(sf::Color::Cyan);
        inputBoxes[i].setPosition(300, 120 + i * 80);

        inputs[i].setFont(font);
        inputs[i].setCharacterSize(20);
        inputs[i].setFillColor(sf::Color::Black);
        inputs[i].setPosition(305, 125 + i * 80);
    }

    sf::RectangleShape submitButton(sf::Vector2f(200.f, 50.f));
    submitButton.setFillColor(sf::Color(70, 130, 180));
    submitButton.setPosition(350, 400);

    sf::Text submitText("Calculate", font, 24);
    submitText.setFillColor(sf::Color::White);
    submitText.setPosition(
        submitButton.getPosition().x + (200 - submitText.getLocalBounds().width) / 2,
        submitButton.getPosition().y + 10
    );

    sf::Text errorMessage("", font, 18);
    errorMessage.setFillColor(sf::Color::Red);
    errorMessage.setPosition(300, 470);

    int activeField = -1;

    while (installmentWindow.isOpen()) {
        sf::Event event;
        while (installmentWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                installmentWindow.close();
                return;
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(installmentWindow);
                activeField = -1;
                for (int i = 0; i < 3; i++) {
                    if (inputBoxes[i].getGlobalBounds().contains((sf::Vector2f)mousePos)) {
                        activeField = i;
                    }
                }

                if (submitButton.getGlobalBounds().contains((sf::Vector2f)mousePos)) {
                    if (inputStrings[0].empty() || inputStrings[1].empty() || inputStrings[2].empty()) {
                        errorMessage.setString("All fields are required.");
                    }
                    else {
                        try {
                            std::string modelInput = inputStrings[0];
                            float downPayment = std::stof(inputStrings[1]) / 100.0f;
                            int duration = std::stoi(inputStrings[2]);

                            if (downPayment <= 0 || downPayment > 1 || duration <= 0) {
                                errorMessage.setString("Invalid input values.");
                            }
                            else {
                                bool carFound = false;
                                for (int i = 0; i < carCount; i++) {
                                    if (cars[i]->getmodel() == modelInput && cars[i]->getStock() > 0) {
                                        float totalPrice = cars[i]->getprice();
                                        float downPaymentAmount = totalPrice * downPayment;
                                        float monthlyInstallment = (totalPrice - downPaymentAmount) / duration;

                                        std::ofstream file("installments.txt", std::ios::app);
                                        if (file.is_open()) {
                                            file << "Car Model: " << cars[i]->getmodel() << "\n";
                                            file << "Total Price: $" << totalPrice << "\n";
                                            file << "Down Payment: $" << downPaymentAmount << "\n";
                                            file << "Monthly Installment: $" << monthlyInstallment << " for " << duration << " months\n";
                                            file << "---------------------------\n";
                                            file.close();
                                        }

                                        finalizePurchase(cars[i]->getmodel());
                                        carFound = true;
                                        installmentWindow.close();
                                        break;
                                    }
                                }
                                if (!carFound) {
                                    errorMessage.setString("Car model not found.");
                                }
                            }
                        }
                        catch (...) {
                            errorMessage.setString("Please enter valid numbers.");
                        }
                    }
                }
            }

            if (event.type == sf::Event::TextEntered && activeField != -1) {
                if (event.text.unicode == '\b' && !inputStrings[activeField].empty()) {
                    inputStrings[activeField].pop_back();
                }
                else if (event.text.unicode < 128 && event.text.unicode != '\b') {
                    inputStrings[activeField] += static_cast<char>(event.text.unicode);
                }
                inputs[activeField].setString(inputStrings[activeField]);
            }
        }

        installmentWindow.clear(sf::Color(0, 0, 50));
        installmentWindow.draw(title);
        for (int i = 0; i < 3; i++) {
            installmentWindow.draw(labels[i]);
            installmentWindow.draw(inputBoxes[i]);
            installmentWindow.draw(inputs[i]);
        }
        installmentWindow.draw(submitButton);
        installmentWindow.draw(submitText);
        installmentWindow.draw(errorMessage);
        installmentWindow.display();
    }
}
