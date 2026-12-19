#include "HospitalSystem.h"
#include "InputUtils.h"

#include <functional>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// TODO: ask for patient ID and a new priority (1 High, 2 Medium, 3 Low), save
void HospitalSystem::managePriority() {
    cout << "\n===== PATIENT PRIORITY MANAGEMENT =====\n";
    int id = readInt("Enter patient ID: ");

    Node* node = findNode(id);

    if (node == nullptr) {
        cout << "Patient not found.\n";
        return;
    }

    cout << "1. High\n";
    cout << "2. Medium\n";
    cout << "3. Low\n";

    int priority = readInt("Select priority: ");

    if (priority < 1 || priority > 3) {
        cout << "Invalid priority.\n";
        return;
    }

    node->data.priority = priority;
    saveToFile();

    cout << "Priority updated to " << priorityName(priority) << ".\n";
}

// TODO: use a priority_queue to print all patients from highest to lowest priority
void HospitalSystem::displayPriorityQueue() const {
    // Smaller number means higher priority.
    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    for (Node* current = head; current != nullptr; current = current->next) {
        pq.push({current->data.priority, current->data.id});
    }

    cout << "\n===== PATIENTS BY PRIORITY =====\n";

    if (pq.empty()) {
        cout << "No patient records found.\n";
        return;
    }

    while (!pq.empty()) {
        int priority = pq.top().first;
        int id = pq.top().second;
        pq.pop();

        cout << "Patient ID: " << id
             << " | Priority: " << priorityName(priority) << '\n';
    }
}
