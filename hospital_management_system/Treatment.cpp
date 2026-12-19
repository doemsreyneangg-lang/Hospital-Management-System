#include "HospitalSystem.h"
#include "InputUtils.h"

#include <iostream>

using namespace std;

// TODO: ask for patient ID, read treatment details, add to the patient's treatments, save
void HospitalSystem::manageTreatment() {
    cout << "\n===== TREATMENT MANAGEMENT =====\n";
    int id = readInt("Enter patient ID: ");

    Node* node = findNode(id);

    if (node == nullptr) {
        cout << "Patient not found.\n";
        return;
    }

    Treatment t;
    t.date = readText("Enter treatment date: ");
    t.symptoms = readText("Enter symptoms: ");
    t.treatmentInfo = readText("Enter treatment information: ");
    t.recommendation = readText("Enter doctor recommendation: ");

    node->data.treatments.push_back(t);
    saveToFile();

    cout << "Treatment record saved.\n";
}
