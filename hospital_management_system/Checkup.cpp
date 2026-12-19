#include "HospitalSystem.h"
#include "InputUtils.h"

#include <iostream>

using namespace std;

// TODO: sub-menu: 1) add check-up and push patient ID into checkupQueue
//                 2) show next patient in the queue
//                 3) finish next check-up (pop from the queue)
void HospitalSystem::manageCheckup() {
    cout << "\n===== CHECK-UP MANAGEMENT =====\n";
    cout << "1. Add check-up\n";
    cout << "2. Display next patient in check-up queue\n";
    cout << "3. Finish next check-up (remove from queue)\n";

    int choice = readInt("Choose: ");

    if (choice == 1) {
        int id = readInt("Enter patient ID: ");
        Node* node = findNode(id);

        if (node == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        Checkup c;
        c.date = readText("Enter check-up date: ");
        c.time = readText("Enter check-up time: ");
        c.note = readText("Enter check-up note: ");

        node->data.checkups.push_back(c);
        checkupQueue.push(id);

        saveToFile();
        cout << "Check-up saved and patient added to the queue.\n";
    } else if (choice == 2) {
        while (!checkupQueue.empty() &&
               findNode(checkupQueue.front()) == nullptr) {
            checkupQueue.pop();
        }

        if (checkupQueue.empty()) {
            cout << "The check-up queue is empty.\n";
        } else {
            cout << "Next patient ID: " << checkupQueue.front() << '\n';
        }
    } else if (choice == 3) {
        while (!checkupQueue.empty() &&
               findNode(checkupQueue.front()) == nullptr) {
            checkupQueue.pop();
        }

        if (checkupQueue.empty()) {
            cout << "The check-up queue is empty.\n";
        } else {
            cout << "Finished check-up for patient ID: "
                 << checkupQueue.front() << '\n';
            checkupQueue.pop();
        }
    } else {
        cout << "Invalid choice.\n";
    }
}
