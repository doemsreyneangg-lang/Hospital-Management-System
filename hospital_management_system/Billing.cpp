#include "HospitalSystem.h"
#include "InputUtils.h"

#include <iomanip>
#include <iostream>

using namespace std;

// TODO: sub-menu: 1) add cost  2) mark bill as paid  3) view bill, save after changes
void HospitalSystem::manageBilling() {
    cout << "\n===== BILLING MANAGEMENT =====\n";
    int id = readInt("Enter patient ID: ");

    Node* node = findNode(id);

    if(node == nullptr) {
        cout << "Patient not found.\n";
        return;
    }

    Patient& p = node->data;

    cout << "Current total: $" << fixed << setprecision(2)
         << p.totalBill << '\n';
    cout << "1. Add cost\n";
    cout << "2. Mark bill as paid\n";
    cout << "3. View bill\n";

    int choice = readInt("Choose: ");

    if (choice == 1) {
        double cost = readDouble("Enter check-up/treatment cost: ");
        p.totalBill += cost;
        saveToFile();
        cout << "Cost added. New total: $"
             << fixed << setprecision(2) << p.totalBill << '\n';
    } else if (choice == 2) {
        p.billPaid = true;
        saveToFile();
        cout << "Payment status updated to Paid.\n";
    } else if (choice == 3) {
        cout << "Patient: " << p.name << '\n';
        cout << "Total bill: $" << fixed << setprecision(2)
             << p.totalBill << '\n';
        cout << "Payment status: "
             << (p.billPaid ? "Paid" : "Unpaid") << '\n';
    } else {
        cout << "Invalid choice.\n";
    }
}
