#include "InputUtils.h"

#include <iostream>

using namespace std;

// TODO: keep asking until the user enters a valid whole number, then return it
int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);

        try {
            size_t pos;
            int value = stoi(line, &pos);
            if (pos == line.size()) {
                return value;
            }
        } catch (...) {
            // Ask again when the input is not an integer.
        }

        cout << "Please enter a valid whole number.\n";
    }
}

// TODO: keep asking until the user enters a valid non-negative number, then return it
double readDouble(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);

        try {
            size_t pos;
            double value = stod(line, &pos);
            if (pos == line.size() && value >= 0) {
                return value;
            }
        } catch (...) {
            // Ask again when the input is not a valid number.
        }

        cout << "Please enter a valid non-negative amount.\n";
    }
}

// TODO: show the prompt, read one full line, and return it
string readText(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}
