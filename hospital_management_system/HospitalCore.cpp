#include "HospitalSystem.h"

using namespace std;

// TODO: set head to nullptr, load saved data, add sample patients if the list is empty
HospitalSystem::HospitalSystem() {
}

// TODO: save data, then free the linked list
HospitalSystem::~HospitalSystem() {
}

// TODO: delete every node in the linked list and set head to nullptr
void HospitalSystem::clearList() {
}

// TODO: walk the list and return the node with this patient ID (or nullptr)
Node* HospitalSystem::findNode(int patientID) {
    return nullptr;
}

// TODO: same as above, for const objects
const Node* HospitalSystem::findNode(int patientID) const {
    return nullptr;
}

// TODO: add a new node at the end of the linked list
void HospitalSystem::appendPatient(const Patient& patient) {
}

// TODO: convert 1/2/3 to "High"/"Medium"/"Low"
string HospitalSystem::priorityName(int priority) const {
    return "";
}
