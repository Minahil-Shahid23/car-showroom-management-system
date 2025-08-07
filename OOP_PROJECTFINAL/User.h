#pragma once
#include <string>
using namespace std;

class User {
protected:
    string username;
    string password;
    string firstName;
    string lastName;
    string email;

public:
    User() {}
    User(const string& uname, const string& pword, const string& fName, const string& lName, const string& mail)
        : username(uname), password(pword), firstName(fName), lastName(lName), email(mail) {}
    virtual ~User() {}

    string getUsername() const {
        return username;
    }
    string getPassword() const {
        return password;
    }
    string getFirstName() const {
        return firstName;
    }

    string getLastName() const {
        return lastName;
    }

    string getEmail() const {
        return email;
    }

    // Setter methods if needed
    void setFirstName(const string& fName) {
        firstName = fName;
    }

    void setLastName(const string& lName) {
        lastName = lName;
    }

    void setEmail(const string& mail) {
        email = mail;
    }

    virtual string getRole() const = 0;
};

