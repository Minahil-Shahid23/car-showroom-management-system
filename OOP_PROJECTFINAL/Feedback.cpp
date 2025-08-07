#include "Feedback.h"
#include <iostream>
#include <fstream>
using namespace std;

// Constructor with validation
Feedback::Feedback(const string& name, int rate, const string& comment)
    : customerName(name), comments(comment) {
    if (rate < 1 || rate > 5) {
        cout << "Invalid rating. Setting to default (1).\n";
        rating = 1;
    }
    else {
        rating = rate;
    }
}

// Save feedback to a file
void Feedback::saveFeedback() const {
    ofstream file("feedback.txt", ios::app);
    if (file.is_open()) {
        file << "Customer: " << customerName << endl;
        file << "Rating: " << rating << "/5" << endl;
        file << "Comments: " << comments << endl;
        file << "---------------------------" << endl;
        file.close();
        cout << "Feedback saved successfully!\n";
    }
    else {
        cout << "Error opening feedback file!\n";
    }
}