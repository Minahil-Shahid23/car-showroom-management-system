#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <string>
#include "LoginSystem.h"
#include "Customer.h"
#include "Employee.h"
#include "Manager.h"

using namespace std;

// Function to create buttons
sf::RectangleShape createButton(sf::Vector2f position) {
    sf::RectangleShape button(sf::Vector2f(250.f, 60.f));
    button.setFillColor(sf::Color(70, 130, 180));
    button.setOutlineThickness(2.f);
    button.setOutlineColor(sf::Color::White);
    button.setPosition(position);
    return button;
}

// Function to set text for buttons
void createTextButton(sf::Text& text, const string& label, sf::RectangleShape& button) {
    text.setString(label);
    text.setFillColor(sf::Color::White);
    text.setCharacterSize(22);
    text.setPosition(button.getPosition().x + (button.getSize().x - text.getGlobalBounds().width) / 2.f,
        button.getPosition().y + (button.getSize().y - text.getGlobalBounds().height) / 2.f);
}

void displayInitialWindow(sf::RenderWindow& window, LoginSystem& loginSystem, Customer& customer, Employee& employee, Manager& manager) {
    // Load resources
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cout << "Error loading font\n";
        return;
    }

    sf::SoundBuffer clickBuffer;
    if (!clickBuffer.loadFromFile("button_click.wav")) {  // Make sure you have a sound for button click
        cout << "Error loading button sound\n";
        return;
    }

    sf::Sound clickSound;
    clickSound.setBuffer(clickBuffer);

    sf::Text title("Welcome to Car Showroom", font, 50);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    title.setPosition(window.getSize().x / 2.f - title.getGlobalBounds().width / 2.f, 50.f);

    sf::Text description("Your one-stop car dealership for all types of vehicles.", font, 20);
    description.setFillColor(sf::Color::White);
    description.setPosition(window.getSize().x / 2.f - description.getGlobalBounds().width / 2.f, 150.f);

    // Create buttons and text
    sf::RectangleShape createButtonShape = createButton(sf::Vector2f(window.getSize().x / 2.f - 125.f, 250.f));
    sf::Text createButtonText("Create Account", font, 22);
    createTextButton(createButtonText, "Create Account", createButtonShape);

    sf::RectangleShape loginButtonShape = createButton(sf::Vector2f(window.getSize().x / 2.f - 125.f, 320.f));
    sf::Text loginButtonText("Login", font, 22);
    createTextButton(loginButtonText, "Login", loginButtonShape);

    sf::RectangleShape exitButtonShape = createButton(sf::Vector2f(window.getSize().x / 2.f - 125.f, 390.f));
    sf::Text exitButtonText("Exit", font, 22);
    createTextButton(exitButtonText, "Exit", exitButtonShape);

    // Main loop to display the initial window and handle button actions
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            // Hover effects
            if (createButtonShape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                createButtonShape.setFillColor(sf::Color(100, 149, 237)); // Lighter blue on hover
            }
            else {
                createButtonShape.setFillColor(sf::Color(70, 130, 180)); // Default blue
            }

            if (loginButtonShape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                loginButtonShape.setFillColor(sf::Color(100, 149, 237)); // Lighter blue on hover
            }
            else {
                loginButtonShape.setFillColor(sf::Color(70, 130, 180)); // Default blue
            }

            if (exitButtonShape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                exitButtonShape.setFillColor(sf::Color(100, 149, 237)); // Lighter blue on hover
            }
            else {
                exitButtonShape.setFillColor(sf::Color(70, 130, 180)); // Default blue
            }

            // Button click actions

            if (event.type == sf::Event::MouseButtonPressed) {
                if (createButtonShape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    clickSound.play();
                    loginSystem.createCustomerAccount();  // Create customer account
                }
                else if (loginButtonShape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    clickSound.play();
                    bool status = true;
                    while (true) {
                        // Prompt for login role
                        string role;
                        cout << "Login:\n";
                        cout << "Are you logging in as a Customer, Manager, or Employee? ";
                        cin >> role;

                        bool success = loginSystem.login(role);

                        string roleLower = role;
                        for (char& c : roleLower) c = tolower(c);

                        // Use lowercase checks
                        if (success) {
                            if (roleLower == "customer") {
                                customer.displayDashboard();
                            }
                            else if (roleLower == "employee") {
                                employee.displayEmployeeMenu();
                            }
                            else if (roleLower == "manager") {
                                manager.displayDashboard();
                            }
                        }
                        else {
                            cout << "Invalid login. Please try again.\n";
                            status = false;
                        }
                    }
                }
                else if (exitButtonShape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    clickSound.play();
                    window.close();  // Close the application
                }
            }
        }

        // Render
        window.clear(sf::Color(0, 0, 50));

        window.draw(title);
        window.draw(description);
        window.draw(createButtonShape);
        window.draw(createButtonText);
        window.draw(loginButtonShape);
        window.draw(loginButtonText);
        window.draw(exitButtonShape);
        window.draw(exitButtonText);
        window.display();
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Car Management System");

    // Create instances of LoginSystem, Customer, Employee, and Manager
    LoginSystem loginSystem;
    Customer customer;
    Employee employee;
    Manager manager;

    customer.initializeCars();
    employee.initializeCars();
    manager.initializeCars();

    // Display the initial window
    displayInitialWindow(window, loginSystem, customer, employee, manager);

    return 0;
}