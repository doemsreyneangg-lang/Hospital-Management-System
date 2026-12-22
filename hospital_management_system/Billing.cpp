#include "HospitalSystem.h"
#include "InputUtils.h"

#include <iomanip>
#include <iostream>

using namespace std;

// TODO: sub-menu: 1) add cost  2) mark bill as paid  3) view bill, save after changes
void HospitalSystem:: manageBilling() {
        cout << "\n===== BILLING MANAGEMENT =====\n";

        int id = readInt("Enter patient ID: ");
        Node* node = findNode(id);

        if (node == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        Patient& p = node->data;

        cout << "\nPatient: " << p.name << '\n';
        cout << "Total Bill: $" << fixed
            << setprecision(2) << p.totalBill << '\n';
        cout << "Remaining Balance: $" << p.remainingBalance << '\n';
        cout << "Payment Status: "
            << (p.billPaid ? "Paid" : "Unpaid") << '\n';

        cout << "\n1. Add cost\n";
        cout << "2. Pay bill\n";
        cout << "3. View bill\n";

        int choice = readInt("Choose: ");

        if (choice == 1) {
            double cost = readDouble("Enter treatment cost: ");

            p.totalBill += cost;
            p.remainingBalance += cost;
            p.billPaid = false;

            saveToFile();

            cout << "Cost added successfully!\n";

        } else if (choice == 2) {

            if (p.remainingBalance <= 0) {
                cout << "No remaining balance.\n";
            } else {
                cout << "Payment of $" << p.remainingBalance
                    << " completed.\n";

                p.remainingBalance = 0;
                p.billPaid = true;

                saveToFile();

                cout << "Payment successful!\n";
            }

        } else if (choice == 3) {

            cout << "\n========== PATIENT BILL ==========\n";
            cout << "Patient: " << p.name << '\n';
            cout << "Total Bill: $" << p.totalBill << '\n';
            cout << "Remaining Balance: $"
                << p.remainingBalance << '\n';
            cout << "Payment Status: "
                << (p.billPaid ? "Paid" : "Unpaid") << '\n';
            cout << "==================================\n";

        } else {
            cout << "Invalid choice.\n";
        }
    }