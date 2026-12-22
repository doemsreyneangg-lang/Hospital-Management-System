#include "HospitalSystem.h"
#include "InputUtils.h"

#include <iomanip>
#include <iostream>

using namespace std;

void HospitalSystem::showPatient(const Patient& p) const {
    cout << "\n----------------------------------\n";
    cout << "Patient ID : " << p.id << '\n';
    cout << "Name       : " << p.name << '\n';
    cout << "Age        : " << p.age << '\n';
    cout << "Gender     : " << p.gender << '\n';
    cout << "Phone      : " << p.phone << '\n';
    cout << "Address    : " << p.address << '\n';
    cout << "Priority   : " << priorityName(p.priority) << '\n';
    cout << "Total bill : $" << fixed << setprecision(2)
         << p.totalBill << '\n';
    cout << "Payment    : " << (p.billPaid ? "Paid" : "Unpaid") << '\n';
    cout << "----------------------------------\n";
}

void HospitalSystem::addPatient() {
    Patient p;

    cout << "\n===== REGISTER NEW PATIENT =====\n";

    p.id = readInt("Enter patient ID: ");

    if (p.id <= 0) {
        cout << "Patient ID must be greater than zero.\n";
        return;
    }

    if (findNode(p.id) != nullptr) {
        cout << "This patient ID already exists.\n";
        return;
    }

    p.name = readText("Enter name: ");
    p.age = readInt("Enter age: ");

    if (p.age < 0) {
        cout << "Age cannot be negative.\n";
        return;
    }

    p.gender = readText("Enter gender: ");
    p.phone = readText("Enter phone: ");
    p.address = readText("Enter address: ");

    appendPatient(p);
    saveToFile();

    cout << "Patient registered successfully.\n";
}

void HospitalSystem::displayPatients() const {
        cout << "\n============================== ALL PATIENTS ==============================\n";

        if (head == nullptr) {
            cout << "No patient records found.\n";
            return;
        }

        // Table header
        cout << left
            << setw(12) << "Patient ID"
            << setw(20) << "Name"
            << setw(6)  << "Age"
            << setw(10) << "Gender"
            << setw(15) << "Phone"
            << setw(18) << "Address"
            << setw(10) << "Priority"
            << setw(13) << "Total Bill"
            << setw(12) << "Payment"
            << setw(14) << "Current Pay"
            << setw(15) << "Check-up Date"
            << setw(15) << "Check-up Time"
            << '\n';

        cout << string(160, '-') << '\n';

        Node* current = head;

        while (current != nullptr) {
            const Patient& p = current->data;

            // Get the latest check-up
            string checkupDate = "N/A";
            string checkupTime = "N/A";

            if (!p.checkups.empty()) {
                const Checkup& latest = p.checkups.back();
                checkupDate = latest.date;
                checkupTime = latest.time;
            }

            cout << left
                << setw(12) << p.id
                << setw(20) << p.name
                << setw(6)  << p.age
                << setw(10) << p.gender
                << setw(15) << p.phone
                << setw(18) << p.address
                << setw(10) << priorityName(p.priority)
                << "$" << setw(12) << fixed << setprecision(2)
                << p.totalBill
                << setw(12) << (p.billPaid ? "Paid" : "Unpaid")
                << "$" << setw(13) << fixed << setprecision(2)
                << p.remainingBalance
                << setw(15) << checkupDate
                << setw(15) << checkupTime
                << '\n';

            current = current->next;
        }

        cout << string(160, '-') << '\n';
    }

void HospitalSystem::searchPatient() const {
    cout << "\n========== SEARCH PATIENT ==========\n";
    cout << "1. Search by Patient ID\n";
    cout << "2. Search by Phone Number\n";
    cout << "====================================\n";

    int choice = readInt("Choose search option: ");

    Node* current = head;
    bool found = false;

    if (choice == 1) {
        int id = readInt("Enter Patient ID: ");

        while (current != nullptr) {
            if (current->data.id == id) {
                cout << "\nPatient found successfully!\n";
                showPatient(current->data);
                found = true;
                break;
            }

            current = current->next;
        }

    } else if (choice == 2) {
        string phone = readText("Enter Phone Number: ");

        while (current != nullptr) {
            if (current->data.phone == phone) {
                cout << "\nPatient found successfully!\n";
                showPatient(current->data);
                found = true;
                break;
            }

            current = current->next;
        }

    } else {
        cout << "\nInvalid search option!\n";
        return;
    }

    if (!found) {
        cout << "\nPatient not found!\n";
    }
}

void HospitalSystem::updatePatient() {
    cout << "\n===== UPDATE PATIENT =====\n";
    int id = readInt("Enter patient ID to update: ");

    Node* node = findNode(id);

    if (node == nullptr) {
        cout << "Patient not found.\n";
        return;
    }

    Patient& p = node->data;

    cout << "Press Enter to keep the current value.\n";

    string value;

    value = readText("Name [" + p.name + "]: ");
    if (!value.empty()) p.name = value;

    value = readText("Gender [" + p.gender + "]: ");
    if (!value.empty()) p.gender = value;

    value = readText("Phone [" + p.phone + "]: ");
    if (!value.empty()) p.phone = value;

    value = readText("Address [" + p.address + "]: ");
    if (!value.empty()) p.address = value;

    value = readText("Age [" + to_string(p.age) + "]: ");
    if (!value.empty()) {
        try {
            size_t pos;
            int newAge = stoi(value, &pos);
            if (pos == value.size() && newAge >= 0) {
                p.age = newAge;
            } else {
                cout << "Invalid age; keeping old age.\n";
            }
        } catch (...) {
            cout << "Invalid age; keeping old age.\n";
        }
    }

    saveToFile();
    cout << "Patient information updated.\n";
}

void HospitalSystem::deletePatient() {
    cout << "\n===== DELETE PATIENT =====\n";
    int id = readInt("Enter patient ID to delete: ");

    Node* current = head;
    Node* previous = nullptr;

    while (current != nullptr && current->data.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Patient not found.\n";
        return;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
    saveToFile();

    cout << "Patient deleted successfully.\n";
    cout << "Note: old entries for this ID may still be in the temporary "
            "check-up queue until they reach the front.\n";
}
