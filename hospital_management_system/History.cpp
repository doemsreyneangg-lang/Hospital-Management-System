#include "HospitalSystem.h"
#include "InputUtils.h"

#include <iostream>

using namespace std;

// TODO: ask for patient ID and print all their check-ups and treatments
void HospitalSystem::viewMedicalHistory() const {
    cout << "\n===== MEDICAL HISTORY =====\n";
    int id = readInt("Enter patient ID: ");

    const Node* node = findNode(id);

    if (node == nullptr) {
        cout << "Patient not found.\n";
        return;
    }

    const Patient& p = node->data;

    cout << "\nPatient: " << p.name << " (ID: " << p.id << ")\n";

    cout << "\n--- Previous Check-ups ---\n";

    if (p.checkups.empty()) {
        cout << "No check-up records.\n";
    } else {
        for (size_t i = 0; i < p.checkups.size(); ++i) {
            const Checkup& c = p.checkups[i];
            cout << i + 1 << ". Date: " << c.date
                 << " | Time: " << c.time
                 << " | Note: " << c.note << '\n';
        }
    }

    cout << "\n--- Previous Treatments ---\n";

    if (p.treatments.empty()) {
        cout << "No treatment records.\n";
    } else {
        for (size_t i = 0; i < p.treatments.size(); ++i) {
            const Treatment& t = p.treatments[i];
            cout << i + 1 << ". Date: " << t.date << '\n';
            cout << "   Symptoms: " << t.symptoms << '\n';
            cout << "   Treatment: " << t.treatmentInfo << '\n';
            cout << "   Recommendation: " << t.recommendation << '\n';
        }
    }
}
