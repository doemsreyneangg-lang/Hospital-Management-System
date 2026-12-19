#include "HospitalSystem.h"
#include "InputUtils.h"

#include <iostream>

using namespace std;

// TODO: show the main menu in a loop and call the matching function until the user chooses 0
void HospitalSystem::menu() {
    int choice;

    do {
        cout << "\n========== HOSPITAL PATIENT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Register New Patient\n";
        cout << "2. Manage Check-up\n";
        cout << "3. Manage Patient Priority\n";
        cout << "4. Display Patients by Priority\n";
        cout << "5. Manage Treatment\n";
        cout << "6. Manage Billing\n";
        cout << "7. View Medical History\n";
        cout << "8. Search Patient\n";
        cout << "9. Update Patient Information\n";
        cout << "10. Display All Patients\n";
        cout << "11. Delete Patient\n";
        cout << "0. Exit\n";
        cout << "========================================================\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:  addPatient(); break;
            case 2:  manageCheckup(); break;
            case 3:  managePriority(); break;
            case 4:  displayPriorityQueue(); break;
            case 5:  manageTreatment(); break;
            case 6:  manageBilling(); break;
            case 7:  viewMedicalHistory(); break;
            case 8:  searchPatient(); break;
            case 9:  updatePatient(); break;
            case 10: displayPatients(); break;
            case 11: deletePatient(); break;
            case 0:
                saveToFile();
                cout << "Data saved. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);
}
