#pragma once
#include <string>
using namespace std;

class Feedback {
private:
    string customerName;
    int rating;
    string comments;

public:
    // Constructor
    Feedback(const string& name, int rate, const string& comment);

    // Save feedback to file
    void saveFeedback() const;

    // Getter methods
    string getCustomerName() const { return customerName; }
    int getRating() const { return rating; }
    string getComments() const { return comments; }
};

