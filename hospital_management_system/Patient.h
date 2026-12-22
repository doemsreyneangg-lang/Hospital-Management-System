#pragma once

#include <string>
#include <vector>

// Check-up information
struct Checkup {
    std::string date;
    std::string time;
    std::string note;
};

// Treatment and medical information
struct Treatment {
    std::string date;
    std::string symptoms;
    std::string treatmentInfo;
    std::string recommendation;
};

// Patient information
class Patient {
public:
    int id = 0;
    std::string name;
    int age = 0;
    std::string gender;
    std::string phone;
    std::string address;

    // 1 = High, 2 = Medium, 3 = Low
    int priority = 3;
    double remainingBalance = 0.0;
    double totalBill = 0.0;
    bool billPaid = false;

    std::vector<Checkup> checkups;
    std::vector<Treatment> treatments;
};

// One linked-list node stores one Patient
struct Node {
    Patient data;
    Node* next;

    Node(const Patient& patient) {
        data = patient;
        next = nullptr;
    }
};
