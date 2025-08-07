#include "Manager.h"
#include <iomanip>
#include <fstream>
#include "Feedback.h"
#include "LoginSystem.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <sstream>

#include <iostream>
using namespace std;

//Destructor
Manager::~Manager() {
    for (int i = 0; i < carCount; i++) {
        delete inventory[i];
    }
    for (int i = 0; i < employeeCount; i++) {
        delete employees[i];
    }
    for (int i = 0; i < customerCount; i++) {
        delete customers[i];
    }
}

// Initialize the cars array
void Manager::initializeCars() {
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

    // Display a message indicating initialization is complete
    cout << "Initialized " << carCount << " cars successfully.\n";
    cout << "Inventory after initialization:\n";
    for (int i = 0; i < carCount; i++) {
        cout << "Car " << i << ": " << inventory[i]->getmodel() << endl;
    }
    delete[] sedans;
    delete[] sportsCars;
    delete[] suvs;
}

// Add Car to Inventory
void Manager::addCarToInventory(string model, float price, string fuel, float mileage, string color/*, string feat[5]*/, int stock, string tyreType, float paintCost, float tyreCost, string image, float cost) {

    if (carCount < MAX_CARS) {
        inventory[carCount++] = new Car(model, price, fuel, mileage, color, stock, tyreType, paintCost, tyreCost, image, cost);
        cout << "Car added to inventory successfully!\n";
    }
    else {
        cerr << "Error: Inventory is full!\n";
    }
}

// Apply Discount on a Car
void Manager::applyDiscounts(const string& model, float discountPercentage) {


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

// Generate Inventory Report
void Manager::generateInventoryReport() {
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cout << "Error loading font\n";
        return;
    }

    sf::RenderWindow window(sf::VideoMode(900, 600), "Inventory Report");
    window.setFramerateLimit(60);

    // Background color
    sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
    background.setFillColor(sf::Color(0, 0, 50));  // Dark navy

    // Title
    sf::Text title("Inventory Report", font, 36);
    title.setFillColor(sf::Color(255, 255, 255));
    title.setStyle(sf::Text::Bold);
    title.setPosition(280.f, 20.f);

    const float cardHeight = 160.f;
    const float cardSpacing = 20.f;
    float scrollOffset = 0.f;
    float maxScroll = std::max(0.f, carCount * (cardHeight + cardSpacing) - 430.f);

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
        }

        window.clear();
        window.draw(background);
        window.draw(title);

        // Draw car inventory cards
        for (int i = 0; i < carCount; ++i) {
            float top = 100.f + i * (cardHeight + cardSpacing) - scrollOffset;
            if (top > 600.f || top + cardHeight < 0.f) continue;

            // Card box
            sf::RectangleShape card(sf::Vector2f(800.f, cardHeight));
            card.setPosition(50.f, top);
            card.setFillColor(sf::Color(60, 60, 60));  // Slightly lighter dark
            card.setOutlineThickness(2.f);
            card.setOutlineColor(sf::Color::White);

            // Car info
            sf::Text info;
            info.setFont(font);
            info.setCharacterSize(20);
            info.setFillColor(sf::Color::White);
            std::ostringstream details;
            details << "Model: " << inventory[i]->getmodel() << "    "
                << "Fuel: " << inventory[i]->getfuel() << "    "
                << "Color: " << inventory[i]->getcolor() << "\n"
                << "Price: $" << inventory[i]->getprice()
                << "     Cost: $" << inventory[i]->getCost() << "\n"
                << "Mileage: " << inventory[i]->getmileage() << " km/l";

            info.setString(details.str());
            info.setPosition(70.f, top + 20.f);

            window.draw(card);
            window.draw(info);
        }

        window.display();
    }
}

void Manager::analyzeCustomerFeedback() {
    std::ifstream file("feedback.txt");
    if (!file.is_open()) {
        std::cout << "Error: Could not open feedback file." << std::endl;
        return;
    }

    sf::RenderWindow window(sf::VideoMode(900, 600), "Customer Feedback");

    // Background
    sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
    background.setFillColor(sf::Color(0, 0, 50)); // Consistent dark blue

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return;
    }

    // Title
    sf::Text titleText("Customer Feedback", font, 36);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(260, 20);

    // Feedback container
    sf::RectangleShape feedbackBox(sf::Vector2f(800, 400));
    feedbackBox.setFillColor(sf::Color(255, 255, 255, 220));
    feedbackBox.setPosition(50, 100);

    // Read file content
    std::string line, fullFeedback;
    while (getline(file, line)) {
        fullFeedback += line + "\n";
    }
    file.close();

    // Feedback text
    sf::Text feedbackText(fullFeedback, font, 20);
    feedbackText.setFillColor(sf::Color(30, 30, 30));
    feedbackText.setPosition(65, 115); // Padding

    // Back button
    sf::RectangleShape backButton(sf::Vector2f(250, 50));
    backButton.setFillColor(sf::Color(70, 130, 180)); // Steel blue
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

        window.clear();
        window.draw(background);
        window.draw(titleText);
        window.draw(feedbackBox);
        window.draw(feedbackText);
        window.draw(backButton);
        window.draw(backText);
        window.display();
    }
}



// Export Data to CSV
void Manager::exportToCSV() {
    ofstream file("inventory.csv");
    if (file.is_open()) {
        file << "Model,Price,Fuel,Mileage,Color,Stock\n";
        for (int i = 0; i < carCount; i++) {
            file << inventory[i]->getmodel() << ","
                << inventory[i]->getprice() << ","
                << inventory[i]->getfuel() << ","
                << inventory[i]->getmileage() << ","
                << inventory[i]->getcolor() << ","
                << inventory[i]->getStock() << "\n";
        }
        file.close();
        cout << "Data exported to inventory.csv\n";
    }
    else {
        cerr << "Error exporting data to CSV\n";
    }
}

void Manager::addEmployee(Employee* employee) {
    if (employeeCount < MAX_EMPLOYEES) {
        employees[employeeCount++] = employee;
    }
    else {
        cout << "Employee list is full!" << endl;
    }
}





void Manager::stockAlert(int threshold) {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Stock Alert");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cout << "Error loading font\n";
        return;
    }

    // Background (updated color)
    sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
    background.setFillColor(sf::Color(0, 0, 50)); // Changed to deep navy blue

    // Title
    sf::Text title("Low Stock Alerts", font, 36);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    title.setPosition(270.f, 20.f);

    // Exit Button
    sf::RectangleShape exitButton(sf::Vector2f(120.f, 40.f));
    exitButton.setFillColor(sf::Color(200, 50, 50)); // Red
    exitButton.setOutlineThickness(2.f);
    exitButton.setOutlineColor(sf::Color::White);
    exitButton.setPosition(380.f, 540.f);

    sf::Text exitText("Close", font, 20);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(exitButton.getPosition().x + 30.f, exitButton.getPosition().y + 5.f);

    // No alerts message
    sf::Text noAlertMessage("All cars are sufficiently stocked.", font, 24);
    noAlertMessage.setFillColor(sf::Color::White);
    noAlertMessage.setPosition(250.f, 300.f);

    // Low-stock cards
    sf::RectangleShape carCards[MAX_CARS];
    sf::Text carTexts[MAX_CARS];

    int xStart = 80, yStart = 100, cardWidth = 220, cardHeight = 120, xSpacing = 30, ySpacing = 30;
    int x = xStart, y = yStart;

    int carCardCount = 0;

    for (int i = 0; i < carCount; i++) {
        if (inventory[i]->getStock() <= threshold && carCardCount < MAX_CARS) {
            sf::RectangleShape card(sf::Vector2f(cardWidth, cardHeight));
            card.setFillColor(sf::Color(50, 50, 50)); // Card color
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

            // Grid layout
            x += cardWidth + xSpacing;
            if (x + cardWidth > window.getSize().x) {
                x = xStart;
                y += cardHeight + ySpacing;
            }
        }
    }

    // Main loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (exitButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    window.close();
                }
            }
        }

        // Draw
        window.clear();
        window.draw(background);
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



//void Manager::saveSalesData() {
//    ofstream file("sales_data.txt", ios::app);
//    if (file.is_open()) {
//        file << "Total Sales: $" << fixed << setprecision(2) << totalSales<< endl;
//        file << "Total Cost: $" << fixed << setprecision(2) << totalCost << endl;
//        file << "Profit: $" << fixed << setprecision(2) << profit << endl;
//        file << "----------------------------" << endl;
//        file.close();
//    }
//    else {
//        cout << "Error saving sales data!" << endl;
//    }
//}

void Manager::generateSalesReport() {
    std::ifstream file("sales.txt");
    if (!file.is_open()) {
        std::cout << "Error: Could not open sales file." << std::endl;
        return;
    }

    // Load font
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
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

    // Background Color (deep navy blue)
    sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
    background.setFillColor(sf::Color(0, 0, 50)); // Your requested color

    // Title
    sf::Text title("Sales Report", font, 36);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    title.setPosition(320.f, 20.f);

    // Sales Data Text
    sf::Text salesTexts[100];
    for (int i = 0; i < lineCount; i++) {
        salesTexts[i].setFont(font);
        salesTexts[i].setString(salesData[i]);
        salesTexts[i].setCharacterSize(20);
        salesTexts[i].setFillColor(sf::Color::White);
        salesTexts[i].setPosition(50.f, 100.f + i * 30.f);
    }

    // Scroll control
    float scrollOffset = 0.f;
    float maxScroll = std::max(0.f, lineCount * 30.f - 400.f);

    // Exit Button
    sf::RectangleShape exitButton(sf::Vector2f(150.f, 50.f));
    exitButton.setFillColor(sf::Color(200, 50, 50));
    exitButton.setOutlineThickness(2.f);
    exitButton.setOutlineColor(sf::Color::White);
    exitButton.setPosition(375.f, 520.f);

    sf::Text exitText("Close", font, 24);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(
        exitButton.getPosition().x + (exitButton.getSize().x - exitText.getLocalBounds().width) / 2.f,
        exitButton.getPosition().y + (exitButton.getSize().y - exitText.getLocalBounds().height) / 2.f - 5
    );

    // Render Loop
    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Scroll
            if (event.type == sf::Event::MouseWheelScrolled) {
                if (event.mouseWheelScroll.delta > 0)
                    scrollOffset = std::max(0.f, scrollOffset - 30.f);
                else if (event.mouseWheelScroll.delta < 0)
                    scrollOffset = std::min(maxScroll, scrollOffset + 30.f);
            }

            // Exit Button Click
            if (event.type == sf::Event::MouseButtonPressed) {
                if (exitButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
                    window.close();
                }
            }
        }

        // Hover effect
        if (exitButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
            exitButton.setFillColor(sf::Color(255, 70, 70));
        }
        else {
            exitButton.setFillColor(sf::Color(200, 50, 50));
        }

        // Draw
        window.clear();
        window.draw(background);
        window.draw(title);

        for (int i = 0; i < lineCount; i++) {
            sf::Text temp = salesTexts[i];
            temp.move(0.f, -scrollOffset);
            if (temp.getPosition().y > 80.f && temp.getPosition().y < 560.f)
                window.draw(temp);
        }

        window.draw(exitButton);
        window.draw(exitText);
        window.display();
    }
}


void Manager::viewStockReport() const {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Stock Report");

    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cout << "Error loading font\n";
        return;
    }

    sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
    background.setFillColor(sf::Color(0, 0, 50));

    sf::Text title("Stock Availability Report", font, 36);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    title.setPosition(220.f, 20.f);

    sf::Text headerModel("Car Model", font, 24);
    headerModel.setFillColor(sf::Color::White);
    headerModel.setPosition(120.f, 100.f);

    sf::Text headerStock("Stock", font, 24);
    headerStock.setFillColor(sf::Color::White);
    headerStock.setPosition(500.f, 100.f);

    sf::RectangleShape rows[100];
    sf::Text modelTexts[100], stockTexts[100];

    float rowStartY = 150.f, rowHeight = 40.f;
    for (int i = 0; i < carCount; i++) {
        rows[i].setSize(sf::Vector2f(700.f, rowHeight));
        rows[i].setFillColor(i % 2 == 0 ? sf::Color(60, 60, 60) : sf::Color(80, 80, 80));
        rows[i].setPosition(100.f, rowStartY + i * rowHeight);

        modelTexts[i].setFont(font);
        modelTexts[i].setString(inventory[i]->getmodel());
        modelTexts[i].setCharacterSize(20);
        modelTexts[i].setFillColor(sf::Color::White);
        modelTexts[i].setPosition(120.f, rows[i].getPosition().y + 5.f);

        stockTexts[i].setFont(font);
        stockTexts[i].setString(std::to_string(inventory[i]->getStock()));
        stockTexts[i].setCharacterSize(20);
        stockTexts[i].setFillColor(sf::Color::White);
        stockTexts[i].setPosition(510.f, rows[i].getPosition().y + 5.f);
    }

    sf::RectangleShape exitButton(sf::Vector2f(150.f, 45.f));
    exitButton.setPosition(375.f, 530.f);
    exitButton.setFillColor(sf::Color(200, 50, 50));

    sf::Text exitText("Close", font, 22);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(exitButton.getPosition().x + 45.f, exitButton.getPosition().y + 7.f);

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                if (exitButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
                    window.close();
                }
            }
        }

        if (exitButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
            exitButton.setFillColor(sf::Color(255, 70, 70));
        }
        else {
            exitButton.setFillColor(sf::Color(200, 50, 50));
        }

        window.clear();
        window.draw(background);
        window.draw(title);
        window.draw(headerModel);
        window.draw(headerStock);

        for (int i = 0; i < carCount; i++) {
            window.draw(rows[i]);
            window.draw(modelTexts[i]);
            window.draw(stockTexts[i]);
        }

        window.draw(exitButton);
        window.draw(exitText);
        window.display();
    }
}



void Manager::viewInventory() {
    if (carCount == 0) {
        sf::RenderWindow noCarWindow(sf::VideoMode(600, 300), "No Cars Available");
        sf::Font font;
        if (!font.loadFromFile("Arial.ttf")) {
            std::cerr << "Error loading font!\n";
            return;
        }

        sf::Text message("No cars in inventory.", font, 24);
        message.setFillColor(sf::Color::White);
        message.setPosition(160, 120);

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

    sf::RenderWindow window(sf::VideoMode(900, 600), "Car Inventory");

    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cerr << "Error loading font!\n";
        return;
    }

    sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
    background.setFillColor(sf::Color(0, 0, 50));

    sf::Text title("Available Cars in Inventory", font, 30);
    title.setFillColor(sf::Color::White);
    title.setPosition(200, 20);

    sf::Text instructions("Use UP/DOWN keys to scroll | ESC to exit", font, 16);
    instructions.setFillColor(sf::Color(180, 180, 180));
    instructions.setPosition(230, 70);

    int currentCarIndex = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up)
                    currentCarIndex = (currentCarIndex > 0) ? currentCarIndex - 1 : carCount - 1;
                else if (event.key.code == sf::Keyboard::Down)
                    currentCarIndex = (currentCarIndex + 1) % carCount;
            }
        }

        window.clear();
        window.draw(background);
        window.draw(title);
        window.draw(instructions);

        Car* car = inventory[currentCarIndex];
        std::ostringstream details;
        details << "Model: " << car->getmodel() << "\n"
            << "Price: $" << car->getprice() << "\n"
            << "Fuel: " << car->getfuel() << "\n"
            << "Mileage: " << car->getmileage() << " km/l\n"
            << "Color: " << car->getcolor() << "\n"
            << "Stock: " << car->getStock();

        sf::Text carDetails(details.str(), font, 20);
        carDetails.setFillColor(sf::Color::White);
        carDetails.setPosition(50, 130);
        window.draw(carDetails);

        sf::Texture carImageTexture;
        if (carImageTexture.loadFromFile(car->getimage())) {
            sf::Sprite carImage(carImageTexture);
            carImage.setPosition(600, 130);
            carImage.setScale(0.4f, 0.4f);
            window.draw(carImage);
        }

        window.display();
    }
}




void Manager::displayDashboard() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Manager Dashboard");

    // Background color
    sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
    background.setFillColor(sf::Color(0, 0, 50)); // Dark navy

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return;
    }

    // Load click sound
    sf::SoundBuffer clickBuffer;
    if (!clickBuffer.loadFromFile("button_click.wav")) {
        std::cerr << "Error loading button click sound!" << std::endl;
    }
    sf::Sound clickSound;
    clickSound.setBuffer(clickBuffer);

    // Title
    sf::Text title("Manager Dashboard", font, 40);
    title.setFillColor(sf::Color::Cyan);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(2);
    title.setPosition((900 - title.getLocalBounds().width) / 2, 20);

    // Buttons and labels
    const int buttonCount = 11;
    sf::RectangleShape buttons[buttonCount];
    sf::Text labels[buttonCount];
    std::string labelTexts[] = {
        "View Inventory", "View Stock Report", "Add Car to Inventory",
        "Add Employee", "Apply Discount", "Generate Sales Report",
        "Generate Inventory Report", "Analyze Customer Feedback",
        "Stock Alert", "Export to CSV", "Logout"
    };

    float buttonWidth = 300.f;
    float buttonHeight = 50.f;
    float leftX = 50.f, rightX = 550.f;
    float startY = 100.f, gapY = 60.f;

    for (int i = 0; i < buttonCount; ++i) {
        buttons[i].setSize(sf::Vector2f(buttonWidth, buttonHeight));
        buttons[i].setFillColor(sf::Color(100, 149, 237));  // Cornflower blue
        buttons[i].setOutlineColor(sf::Color::White);
        buttons[i].setOutlineThickness(2.f);

        float x = (i == 10) ? (900 - buttonWidth) / 2 : (i < 5 ? leftX : rightX);
        float y = (i == 10) ? 500.f : (startY + (i % 5) * gapY);
        buttons[i].setPosition(x, y);

        labels[i].setFont(font);
        labels[i].setCharacterSize(20);
        labels[i].setFillColor(i == 10 ? sf::Color::White : sf::Color::Black);
        labels[i].setString(labelTexts[i]);
        labels[i].setPosition(
            x + (buttonWidth - labels[i].getLocalBounds().width) / 2,
            y + (buttonHeight - labels[i].getLocalBounds().height) / 2 - 5
        );
        if (i == 10) {
            buttons[i].setFillColor(sf::Color(255, 69, 0)); // OrangeRed for logout
        }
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
                for (int i = 0; i < buttonCount; ++i) {
                    if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                        clickSound.play();

                        // Button actions
                        switch (i) {
                        case 0:
                            viewInventory();
                            break;
                        case 1:
                            viewStockReport();
                            break;
                        case 2: {
                            sf::RenderWindow window(sf::VideoMode(900, 600), "Add Car to Inventory");

                            // Load font
                            sf::Font font;
                            if (!font.loadFromFile("arial.ttf")) {
                                std::cout << "Error loading font\n";
                                return;
                            }

                            // Load sound
                            sf::SoundBuffer clickBuffer;
                            if (!clickBuffer.loadFromFile("button_click.wav")) {
                                std::cout << "Error loading sound\n";
                                return;
                            }
                            sf::Sound clickSound(clickBuffer);

                            // Background
                            sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
                            background.setFillColor(sf::Color(0, 0, 50)); // Consistent dark blue

                            // Title
                            sf::Text title("Add Car to Inventory", font, 34);
                            title.setFillColor(sf::Color::Cyan);
                            title.setStyle(sf::Text::Bold);
                            title.setPosition((900 - title.getLocalBounds().width) / 2, 20.f);

                            // Fields
                            const int fieldCount = 11;
                            sf::Text labels[fieldCount];
                            sf::RectangleShape inputBoxes[fieldCount];
                            std::string inputs[fieldCount] = {};
                            int activeField = 0;

                            std::string labelTexts[fieldCount] = {
                                "Car Model", "Category (Sedan/SUV/Sports)", "Stock Quantity",
                                "Price ($)", "Fuel Type (Petrol/Diesel/Electric)", "Mileage (km/l)",
                                "Color", "Tire Type", "Paint Cost ($)", "Tire Cost ($)", "Car Cost ($)"
                            };

                            float startY = 80.f;
                            float spacing = 40.f;

                            for (int i = 0; i < fieldCount; ++i) {
                                labels[i].setFont(font);
                                labels[i].setString(labelTexts[i] + ":");
                                labels[i].setCharacterSize(18);
                                labels[i].setFillColor(sf::Color::White);
                                labels[i].setPosition(50.f, startY + i * spacing);

                                inputBoxes[i].setSize(sf::Vector2f(600.f, 30.f));
                                inputBoxes[i].setFillColor(sf::Color(230, 230, 230));
                                inputBoxes[i].setOutlineThickness(2.f);
                                inputBoxes[i].setOutlineColor(sf::Color::Black);
                                inputBoxes[i].setPosition(250.f, startY + i * spacing);
                            }

                            // Submit Button
                            sf::RectangleShape submitBtn(sf::Vector2f(200.f, 40.f));
                            submitBtn.setFillColor(sf::Color(0, 180, 0));
                            submitBtn.setPosition(350.f, startY + fieldCount * spacing + 20.f);

                            sf::Text submitText("Submit", font, 20);
                            submitText.setFillColor(sf::Color::White);
                            submitText.setPosition(410.f, submitBtn.getPosition().y + 8.f);

                            sf::Text message("", font, 22);

                            while (window.isOpen()) {
                                sf::Event event;
                                while (window.pollEvent(event)) {
                                    if (event.type == sf::Event::Closed) {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed) {
                                        if (event.key.code == sf::Keyboard::Down && activeField < fieldCount - 1) {
                                            activeField++;
                                            clickSound.play();
                                        }
                                        else if (event.key.code == sf::Keyboard::Up && activeField > 0) {
                                            activeField--;
                                            clickSound.play();
                                        }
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
                                        if (submitBtn.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                                            clickSound.play();
                                            try {
                                                std::string model = inputs[0];
                                                std::string category = inputs[1];
                                                int stock = std::stoi(inputs[2]);
                                                float price = std::stof(inputs[3]);
                                                std::string fuel = inputs[4];
                                                float mileage = std::stof(inputs[5]);
                                                std::string color = inputs[6];
                                                std::string tireType = inputs[7];
                                                float paintCost = std::stof(inputs[8]);
                                                float tireCost = std::stof(inputs[9]);
                                                float cost = std::stof(inputs[10]);

                                                addCarToInventory(model, price, fuel, mileage, color, stock, tireType, paintCost, tireCost, "car.jpg", cost);

                                                message.setString("✅ Car added successfully!");
                                                message.setFillColor(sf::Color::Green);
                                            }
                                            catch (...) {
                                                message.setString("❌ Invalid input!");
                                                message.setFillColor(sf::Color::Red);
                                            }
                                            message.setPosition((900 - message.getLocalBounds().width) / 2, submitBtn.getPosition().y + 60.f);
                                        }
                                    }
                                }

                                // Highlight active field
                                for (int i = 0; i < fieldCount; ++i) {
                                    inputBoxes[i].setOutlineColor(i == activeField ? sf::Color::Blue : sf::Color::Black);
                                }

                                // Draw UI
                                window.clear();
                                window.draw(background);
                                window.draw(title);

                                for (int i = 0; i < fieldCount; ++i) {
                                    window.draw(labels[i]);
                                    window.draw(inputBoxes[i]);

                                    sf::Text typedText(inputs[i], font, 18);
                                    typedText.setFillColor(sf::Color::Black);
                                    typedText.setPosition(inputBoxes[i].getPosition().x + 5.f, inputBoxes[i].getPosition().y + 5.f);
                                    window.draw(typedText);
                                }

                                window.draw(submitBtn);
                                window.draw(submitText);
                                window.draw(message);

                                window.display();
                            }

                            break;
                        }


                        case 3: {
                            // Load font
                            sf::Font font;
                            if (!font.loadFromFile("Arial.ttf")) {
                                std::cout << "Error loading font\n";
                                break;
                            }

                            // Create window
                            sf::RenderWindow window(sf::VideoMode(900, 600), "Add Employee");

                            // Background
                            sf::RectangleShape background(sf::Vector2f(900.f, 600.f));
                            background.setFillColor(sf::Color(0, 0, 50)); // Consistent dark background

                            // Title
                            sf::Text title("Add Employee", font, 30);
                            title.setFillColor(sf::Color::White);
                            title.setStyle(sf::Text::Bold);
                            title.setPosition(340.f, 20.f);

                            // Labels and Input Fields
                            const int fieldCount = 5;
                            sf::Text labels[fieldCount];
                            sf::RectangleShape inputBoxes[fieldCount];
                            std::string inputs[fieldCount] = {};
                            int activeField = 0;

                            std::string labelTexts[fieldCount] = {
                                "Username:", "Password:", "First Name:", "Last Name:", "Email:"
                            };

                            float startY = 80.f;
                            float spacingY = 60.f;
                            for (int i = 0; i < fieldCount; i++) {
                                labels[i].setFont(font);
                                labels[i].setString(labelTexts[i]);
                                labels[i].setCharacterSize(20);
                                labels[i].setFillColor(sf::Color::White);
                                labels[i].setPosition(100.f, startY + i * spacingY);

                                inputBoxes[i].setSize(sf::Vector2f(500.f, 35.f));
                                inputBoxes[i].setFillColor(sf::Color(200, 200, 200));
                                inputBoxes[i].setOutlineColor(sf::Color::Black);
                                inputBoxes[i].setOutlineThickness(1.f);
                                inputBoxes[i].setPosition(250.f, startY + i * spacingY);
                            }

                            // Submit button
                            sf::RectangleShape submitButton(sf::Vector2f(200.f, 40.f));
                            submitButton.setFillColor(sf::Color(100, 100, 255));
                            submitButton.setPosition(350.f, startY + fieldCount * spacingY + 10.f);

                            sf::Text submitText("Add Employee", font, 22);
                            submitText.setFillColor(sf::Color::White);
                            submitText.setPosition(375.f, startY + fieldCount * spacingY + 15.f);

                            // Message display
                            sf::Text message("", font, 20);
                            message.setPosition(250.f, startY + fieldCount * spacingY + 70.f);

                            while (window.isOpen()) {
                                sf::Event event;
                                while (window.pollEvent(event)) {
                                    if (event.type == sf::Event::Closed) window.close();

                                    if (event.type == sf::Event::KeyPressed) {
                                        if (event.key.code == sf::Keyboard::Up && activeField > 0) activeField--;
                                        else if (event.key.code == sf::Keyboard::Down && activeField < fieldCount - 1) activeField++;
                                    }

                                    if (event.type == sf::Event::TextEntered) {
                                        if (event.text.unicode == '' && !inputs[activeField].empty()) {
                                            inputs[activeField].pop_back();
                                        }
                                        else if (event.text.unicode < 128) {
                                            inputs[activeField] += static_cast<char>(event.text.unicode);
                                        }
                                    }

                                    if (event.type == sf::Event::MouseButtonPressed) {
                                        for (int i = 0; i < fieldCount; i++) {
                                            if (inputBoxes[i].getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                                                activeField = i;
                                            }
                                        }
                                        if (submitButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                                            Employee* newEmp = new Employee(inputs[0], inputs[1], inputs[2], inputs[3], inputs[4]);
                                            addEmployee(newEmp);
                                            std::ofstream file("employees.txt", std::ios::app);
                                            if (file.is_open()) {
                                                file << inputs[0] << inputs[1] << inputs[2] << inputs[3] << inputs[4] << std::endl;
                                                file.close();
                                            }
                                            message.setFillColor(sf::Color::Green);
                                            message.setString("Employee added successfully!");
                                        }
                                    }
                                }

                                for (int i = 0; i < fieldCount; i++) {
                                    inputBoxes[i].setOutlineColor(i == activeField ? sf::Color(100, 100, 255) : sf::Color::Black);
                                }

                                window.clear();
                                window.draw(background);
                                window.draw(title);
                                for (int i = 0; i < fieldCount; i++) {
                                    window.draw(labels[i]);
                                    window.draw(inputBoxes[i]);
                                    sf::Text inputText(inputs[i], font, 18);
                                    inputText.setFillColor(sf::Color::Black);
                                    inputText.setPosition(inputBoxes[i].getPosition().x + 5.f, inputBoxes[i].getPosition().y + 5.f);
                                    window.draw(inputText);
                                }
                                window.draw(submitButton);
                                window.draw(submitText);
                                window.draw(message);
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

                            sf::Text title("Apply Discount", font, 30);
                            title.setFillColor(sf::Color::White);
                            title.setStyle(sf::Text::Bold);
                            title.setPosition(330.f, 20.f);

                            sf::Text labels[2];
                            sf::RectangleShape inputBoxes[2];
                            std::string inputs[2] = {};
                            int activeField = 0;

                            std::string labelTexts[2] = {
                                "Enter car model:", "Enter discount%:"
                            };

                            float startY = 100.f;
                            float spacingY = 60.f;
                            for (int i = 0; i < 2; i++) {
                                labels[i].setFont(font);
                                labels[i].setString(labelTexts[i]);
                                labels[i].setCharacterSize(20);
                                labels[i].setFillColor(sf::Color::White);
                                labels[i].setPosition(100.f, startY + i * spacingY);

                                inputBoxes[i].setSize(sf::Vector2f(500.f, 35.f));
                                inputBoxes[i].setFillColor(sf::Color(200, 200, 200));
                                inputBoxes[i].setOutlineColor(sf::Color::Black);
                                inputBoxes[i].setOutlineThickness(1.f);
                                inputBoxes[i].setPosition(350.f, startY + i * spacingY);
                            }

                            sf::RectangleShape submitButton(sf::Vector2f(200.f, 40.f));
                            submitButton.setFillColor(sf::Color(100, 100, 255));
                            submitButton.setPosition(350.f, startY + 2 * spacingY + 20.f);

                            sf::Text submitText("Apply Discount", font, 22);
                            submitText.setFillColor(sf::Color::White);
                            submitText.setPosition(365.f, startY + 2 * spacingY + 25.f);

                            sf::Text message("", font, 20);
                            message.setPosition(100.f, startY + 3 * spacingY + 20.f);

                            while (window.isOpen()) {
                                sf::Event event;
                                while (window.pollEvent(event)) {
                                    if (event.type == sf::Event::Closed) window.close();

                                    if (event.type == sf::Event::KeyPressed) {
                                        if (event.key.code == sf::Keyboard::Up && activeField > 0) activeField--;
                                        else if (event.key.code == sf::Keyboard::Down && activeField < 1) activeField++;
                                    }

                                    if (event.type == sf::Event::TextEntered) {
                                        if (event.text.unicode == '' && !inputs[activeField].empty()) {
                                            inputs[activeField].pop_back();
                                        }
                                        else if (event.text.unicode < 128) {
                                            if (activeField == 1 && (!isdigit(event.text.unicode) && event.text.unicode != '.')) continue;
                                            inputs[activeField] += static_cast<char>(event.text.unicode);
                                        }
                                    }

                                    if (event.type == sf::Event::MouseButtonPressed) {
                                        for (int i = 0; i < 2; i++) {
                                            if (inputBoxes[i].getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                                                activeField = i;
                                            }
                                        }
                                        if (submitButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                                            float discount = std::stof(inputs[1]);
                                            bool found = false;
                                            for (int i = 0; i < carCount; i++) {
                                                if (inventory[i]->getmodel() == inputs[0]) {
                                                    float newPrice = inventory[i]->getprice() * (1 - discount / 100);
                                                    inventory[i]->setPrice(newPrice);
                                                    std::ostringstream ss;
                                                    ss << "Discount applied. New price for " << inputs[0] << ": $" << newPrice;
                                                    message.setFillColor(sf::Color::Green);
                                                    message.setString(ss.str());
                                                    found = true;
                                                    break;
                                                }
                                            }
                                            if (!found) {
                                                message.setFillColor(sf::Color::Red);
                                                message.setString("Car not found in inventory.");
                                            }
                                        }
                                    }
                                }

                                for (int i = 0; i < 2; i++) {
                                    inputBoxes[i].setOutlineColor(i == activeField ? sf::Color(100, 100, 255) : sf::Color::Black);
                                }

                                window.clear();
                                window.draw(background);
                                window.draw(title);
                                for (int i = 0; i < 2; i++) {
                                    window.draw(labels[i]);
                                    window.draw(inputBoxes[i]);
                                    sf::Text inputText(inputs[i], font, 18);
                                    inputText.setFillColor(sf::Color::Black);
                                    inputText.setPosition(inputBoxes[i].getPosition().x + 5.f, inputBoxes[i].getPosition().y + 5.f);
                                    window.draw(inputText);
                                }
                                window.draw(submitButton);
                                window.draw(submitText);
                                window.draw(message);
                                window.display();
                            }
                            break;
                        }


                       

                        case 5: {

                            generateSalesReport();
                            break;
                        }
                        case 6: {
                            generateInventoryReport();
                            break;
                        }

                        case 7: {
                            analyzeCustomerFeedback();
                            break;
                        }
                        case 8: {
                            int threshold;
                            cout << "Enter stock threshold value: ";
                            cin >> threshold;
                            // Call stockAlert with the specified threshold
                            stockAlert(threshold);
                            break;
                        }
                        case 9: {
                            exportToCSV();
                            break;
                        }

                        case 10: window.close(); return;
                        }
                    }
                }
            }
        }
        // Hover effect
        for (int i = 0; i < buttonCount; ++i) {
            if (buttons[i].getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                buttons[i].setOutlineColor(sf::Color::Cyan);
            }
            else {
                buttons[i].setOutlineColor(sf::Color::White);
            }
        }

        window.clear();
        window.draw(background);
        window.draw(title);
        for (int i = 0; i < buttonCount; ++i) {
            window.draw(buttons[i]);
            window.draw(labels[i]);
        }
        window.display();
    }
}