#include "LoginSystem.h"
#include "User.h"
#include <iostream>
#include "LoginSystem.h"
#include "User.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
using namespace std;




void LoginSystem::createCustomerAccount() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Create Customer Account");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cout << "Error loading font\n";
        return;
    }

    // Load click sound
    sf::SoundBuffer clickBuffer;
    if (!clickBuffer.loadFromFile("button_click.wav")) {
        std::cout << "Error loading click sound\n";
        return;
    }

    sf::Sound clickSound;
    clickSound.setBuffer(clickBuffer);

    // Input labels
    const std::string labels[] = { "First Name", "Last Name", "Email", "Username", "Password" };
    sf::Text textLabels[5];
    sf::RectangleShape inputBoxes[5];
    sf::Text inputTexts[5];
    std::string inputValues[5];

    for (int i = 0; i < 5; ++i) {
        textLabels[i].setFont(font);
        textLabels[i].setCharacterSize(22);
        textLabels[i].setFillColor(sf::Color::White);
        textLabels[i].setString(labels[i] + ":");
        textLabels[i].setPosition(100.f, 50.f + i * 90.f);

        inputBoxes[i].setSize(sf::Vector2f(500.f, 40.f));
        inputBoxes[i].setFillColor(sf::Color(245, 245, 245));
        inputBoxes[i].setPosition(250.f, 50.f + i * 90.f);

        inputTexts[i].setFont(font);
        inputTexts[i].setCharacterSize(20);
        inputTexts[i].setFillColor(sf::Color::Black);
        inputTexts[i].setPosition(255.f, 55.f + i * 90.f);
    }

    int activeField = -1;

    // Create button
    sf::RectangleShape createButton(sf::Vector2f(200.f, 50.f));
    createButton.setFillColor(sf::Color(70, 130, 180)); // steel blue
    createButton.setPosition(350.f, 520.f);
    createButton.setOutlineThickness(2.f);
    createButton.setOutlineColor(sf::Color::White);

    sf::Text createText("Create Account", font, 24);
    createText.setFillColor(sf::Color::White);
    createText.setPosition(
        createButton.getPosition().x + 20,
        createButton.getPosition().y + 10
    );

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                activeField = -1;

                for (int i = 0; i < 5; ++i) {
                    if (inputBoxes[i].getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                        activeField = i;
                        break;
                    }
                }

                if (createButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    clickSound.play();

                    // Validation
                    bool valid = true;
                    for (int i = 0; i < 5; ++i) {
                        if (inputValues[i].empty()) valid = false;
                    }

                    if (inputValues[2].find('@') == std::string::npos || inputValues[2].find('.') == std::string::npos) {
                        valid = false;
                    }

                    if (inputValues[4].length() < 12) {
                        valid = false;
                    }

                    std::ifstream check("customers.txt");
                    std::string uname, pass, fname, lname, mail;
                    while (check >> uname >> pass >> fname >> lname >> mail) {
                        if (uname == inputValues[3]) {
                            valid = false;
                            break;
                        }
                    }

                    if (valid) {
                        std::ofstream file("customers.txt", std::ios::app);
                        file << inputValues[3] << " " << inputValues[4] << " " << inputValues[0]
                            << " " << inputValues[1] << " " << inputValues[2] << "\n";
                        file.close();
                        std::cout << "Account Created Successfully!\n";
                        sf::sleep(sf::seconds(0.5f));
                        window.close();
                    }
                    else {
                        std::cout << "Validation failed. Please check input fields.\n";
                    }
                }
            }

            if (event.type == sf::Event::TextEntered && activeField != -1) {
                char inputChar = static_cast<char>(event.text.unicode);
                if (event.text.unicode == '\b') {
                    if (!inputValues[activeField].empty())
                        inputValues[activeField].pop_back();
                }
                else if (inputChar >= 32 && inputChar <= 126) {
                    inputValues[activeField] += inputChar;
                }

                if (activeField == 4)
                    inputTexts[activeField].setString(std::string(inputValues[activeField].length(), '*'));
                else
                    inputTexts[activeField].setString(inputValues[activeField]);
            }
        }

        window.clear(sf::Color(5, 5, 60)); // dark navy blue

        for (int i = 0; i < 5; ++i) {
            window.draw(textLabels[i]);
            window.draw(inputBoxes[i]);
            window.draw(inputTexts[i]);
        }

        window.draw(createButton);
        window.draw(createText);

        window.display();
    }
}


bool LoginSystem::login(const string& role) {
    string fileName;
    if (role == "Customer") fileName = "customers.txt";
    else if (role == "Employee") fileName = "employees.txt";
    else if (role == "Manager") fileName = "managers.txt";
    else {
        std::cout << "Invalid role.\n";
        return false;
    }

    sf::RenderWindow window(sf::VideoMode(900, 600), "Login - " + role);

    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cout << "Error loading font\n";
        return false;
    }

    sf::SoundBuffer clickBuffer;
    if (!clickBuffer.loadFromFile("button_click.wav")) {
        std::cout << "Error loading sound\n";
        return false;
    }

    sf::Sound clickSound;
    clickSound.setBuffer(clickBuffer);

    // Labels
    sf::Text title("Login to " + role, font, 32);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    title.setPosition(330.f, 40.f);

    sf::Text usernameLabel("Username:", font, 24);
    usernameLabel.setFillColor(sf::Color::White);
    usernameLabel.setPosition(250.f, 130.f);

    sf::Text passwordLabel("Password:", font, 24);
    passwordLabel.setFillColor(sf::Color::White);
    passwordLabel.setPosition(250.f, 220.f);

    // Input Boxes
    sf::RectangleShape usernameBox(sf::Vector2f(400.f, 40.f));
    usernameBox.setFillColor(sf::Color(245, 245, 245));
    usernameBox.setPosition(250.f, 170.f);

    sf::RectangleShape passwordBox(sf::Vector2f(400.f, 40.f));
    passwordBox.setFillColor(sf::Color(245, 245, 245));
    passwordBox.setPosition(250.f, 260.f);

    // Error messages
    sf::Text usernameError("", font, 18);
    usernameError.setFillColor(sf::Color::Red);
    usernameError.setPosition(250.f, 215.f);

    sf::Text passwordError("", font, 18);
    passwordError.setFillColor(sf::Color::Red);
    passwordError.setPosition(250.f, 305.f);

    // Login Button
    sf::RectangleShape loginButton(sf::Vector2f(200.f, 50.f));
    loginButton.setFillColor(sf::Color(70, 130, 180));
    loginButton.setPosition(350.f, 400.f);
    loginButton.setOutlineColor(sf::Color::White);
    loginButton.setOutlineThickness(2);

    sf::Text loginText("Login", font, 24);
    loginText.setFillColor(sf::Color::White);
    loginText.setPosition(
        loginButton.getPosition().x + (loginButton.getSize().x - loginText.getLocalBounds().width) / 2,
        loginButton.getPosition().y + 10.f
    );

    // Input values
    std::string usernameInput, passwordInput;
    sf::Text usernameText("", font, 20);
    usernameText.setFillColor(sf::Color::Black);
    usernameText.setPosition(255.f, 175.f);

    sf::Text passwordText("", font, 20);
    passwordText.setFillColor(sf::Color::Black);
    passwordText.setPosition(255.f, 265.f);

    bool usernameActive = true, passwordActive = false;
    bool isAuthenticated = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return false;
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mouse = sf::Mouse::getPosition(window);

                if (usernameBox.getGlobalBounds().contains(mouse.x, mouse.y)) {
                    usernameActive = true; passwordActive = false;
                }
                else if (passwordBox.getGlobalBounds().contains(mouse.x, mouse.y)) {
                    passwordActive = true; usernameActive = false;
                }
                else if (loginButton.getGlobalBounds().contains(mouse.x, mouse.y)) {
                    clickSound.play();
                    usernameError.setString("");
                    passwordError.setString("");

                    bool valid = true;
                    if (usernameInput.empty()) {
                        usernameError.setString("Username cannot be empty.");
                        valid = false;
                    }
                    if (passwordInput.empty()) {
                        passwordError.setString("Password cannot be empty.");
                        valid = false;
                    }

                    if (valid) {
                        std::ifstream file(fileName);
                        string storedUsername, storedPassword, email, fname, lname;
                        while (file >> storedUsername >> storedPassword >> email >> fname >> lname) {
                            if (storedUsername == usernameInput && storedPassword == passwordInput) {
                                isAuthenticated = true;
                                break;
                            }
                        }
                        file.close();

                        if (isAuthenticated) {
                            std::cout << "Login successful. Welcome, " << usernameInput << "!\n";
                            window.close();
                            return true;
                        }
                        else {
                            passwordError.setString("Invalid username or password.");
                        }
                    }
                }
            }

            if (event.type == sf::Event::TextEntered) {
                char ch = static_cast<char>(event.text.unicode);
                if (event.text.unicode < 128) {
                    if (usernameActive) {
                        if (ch == '\b' && !usernameInput.empty()) usernameInput.pop_back();
                        else if (std::isprint(ch)) usernameInput += ch;
                        usernameText.setString(usernameInput);
                    }
                    else if (passwordActive) {
                        if (ch == '\b' && !passwordInput.empty()) passwordInput.pop_back();
                        else if (std::isprint(ch)) passwordInput += ch;
                        passwordText.setString(string(passwordInput.length(), '*'));
                    }
                }
            }
        }

        // Drawing
        window.clear(sf::Color(0, 0, 50));

        window.draw(title);
        window.draw(usernameLabel); window.draw(usernameBox); window.draw(usernameText); window.draw(usernameError);
        window.draw(passwordLabel); window.draw(passwordBox); window.draw(passwordText); window.draw(passwordError);
        window.draw(loginButton); window.draw(loginText);

        window.display();
    }

    return false;
}
