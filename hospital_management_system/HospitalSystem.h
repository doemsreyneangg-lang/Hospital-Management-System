#pragma once

#include <queue>
#include <string>

#include "Patient.h"

class HospitalSystem {
private:
    Node* head;
    std::queue<int> checkupQueue;

    // HospitalCore.cpp
    Node* findNode(int patientID);
    const Node* findNode(int patientID) const;
    void appendPatient(const Patient& patient);
    std::string priorityName(int priority) const;

    // Storage.cpp
    void seedSamplePatients();
    void exportPatientsToCSV() const;
    void saveToFile() const;
    void loadFromFile();

    // PatientOps.cpp
    void showPatient(const Patient& p) const;

public:
    // HospitalCore.cpp
    HospitalSystem();
    ~HospitalSystem();
    HospitalSystem(const HospitalSystem&) = delete;
    HospitalSystem& operator=(const HospitalSystem&) = delete;
    void clearList();

    // PatientOps.cpp
    void addPatient();
    void displayPatients() const;
    void searchPatient() const;
    void updatePatient();
    void deletePatient();

    // Checkup.cpp
    void manageCheckup();

    // Treatment.cpp
    void manageTreatment();

    // Priority.cpp
    void managePriority();
    void displayPriorityQueue() const;

    // Billing.cpp
    void manageBilling();

    // History.cpp
    void viewMedicalHistory() const;

    // Menu.cpp
    void menu();
};
