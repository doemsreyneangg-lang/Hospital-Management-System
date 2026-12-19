#include "HospitalSystem.h"

using namespace std;

HospitalSystem::HospitalSystem() {
    head = nullptr;
    loadFromFile();

    // Add 20 sample patients only when no records exist
    if (head == nullptr) {
        seedSamplePatients();
    }
}

HospitalSystem::~HospitalSystem() {
    saveToFile();
    clearList();
}

void HospitalSystem::clearList() {
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    head = nullptr;
}

Node* HospitalSystem::findNode(int patientID) {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == patientID) {
            return current;
        }
        current = current->next;
    }

    return nullptr;
}

const Node* HospitalSystem::findNode(int patientID) const {
    const Node* current = head;

    while (current != nullptr) {
        if (current->data.id == patientID) {
            return current;
        }
        current = current->next;
    }

    return nullptr;
}

void HospitalSystem::appendPatient(const Patient& patient) {
    Node* newNode = new Node(patient);

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = newNode;
}

string HospitalSystem::priorityName(int priority) const {
    if (priority == 1) return "High";
    if (priority == 2) return "Medium";
    return "Low";
}
