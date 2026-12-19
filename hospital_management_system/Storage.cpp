#include "HospitalSystem.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

// Wrap a value in quotes for CSV output
static string csvEscape(const string& value) {
    string result = "\"";

    for (char ch : value) {
        if (ch == '"') {
            result += "\"\"";
        } else {
            result += ch;
        }
    }

    result += "\"";
    return result;
}

// TODO: create 20 sample patients (with some check-ups/treatments), append them, then save
void HospitalSystem::seedSamplePatients() {
    string names[20] = {
        "Dara Sok", "Sreyneang Kim", "Sokha Chan",
        "Vanna Lim", "Pisey Heng", "Bopha Chea",
        "Rithy Mao", "Mony Kong", "Sophea Yin",
        "Nita Ly", "Davy Sun", "Borey Phan",
        "Sreymom Keo", "Vicheka Touch", "Kanha Em",
        "Ratha Ouk", "Sophal Noun", "Malis Tep",
        "Chenda Ros", "Veasna Sok"
    };

    int ages[20] = {
        25, 30, 22, 45, 35, 28, 50, 19, 40, 32,
        27, 38, 24, 55, 31, 42, 29, 36, 21, 48
    };

    string genders[20] = {
        "Male", "Female", "Male", "Female", "Female",
        "Female", "Male", "Male", "Female", "Female",
        "Male", "Male", "Female", "Male", "Female",
        "Male", "Male", "Female", "Female", "Male"
    };

    string addresses[20] = {
        "Phnom Penh", "Kandal", "Kampot", "Siem Reap",
        "Battambang", "Phnom Penh", "Takeo", "Kandal",
        "Kampong Cham", "Phnom Penh", "Kampot",
        "Prey Veng", "Siem Reap", "Kandal", "Takeo",
        "Phnom Penh", "Kampong Thom", "Kampot",
        "Battambang", "Phnom Penh"
    };

    for (int i = 0; i < 20; i++) {
        Patient p;

        p.id = 1001 + i;
        p.name = names[i];
        p.age = ages[i];
        p.gender = genders[i];
        p.phone = "012345" + to_string(100 + i);
        p.address = addresses[i];

        // 1 = High, 2 = Medium, 3 = Low
        p.priority = (i % 3) + 1;

        p.totalBill = (i + 1) * 15.0;
        p.billPaid = (i % 2 == 0);

        // Add sample medical history for demonstration
        if (i % 2 == 0) {
            Checkup c;
            c.date = "2026-12-10";
            c.time = "09:00 AM";
            c.note = "General health check-up";
            p.checkups.push_back(c);

            Treatment t;
            t.date = "2026-12-10";
            t.symptoms = "Fever";
            t.treatmentInfo = "General treatment";
            t.recommendation = "Get enough rest";
            p.treatments.push_back(t);
        }

        appendPatient(p);
    }

    saveToFile();

    cout << "20 sample patients loaded successfully!\n";
}

// TODO: write all patients to patients_report.csv (you may add a helper to escape CSV text)
void HospitalSystem::exportPatientsToCSV() const {
    string filename = "patients_report.csv";

    // Show the exact location of the report
    filesystem::path fullPath = filesystem::current_path() / filename;

    cout << "\nSaving Excel report to:\n";
    cout << fullPath.string() << "\n";

    ofstream out(fullPath);

    if (!out.is_open()) {
        cout << "ERROR: Cannot open Excel report.\n";
        cout << "Please close the CSV file in Excel and try again.\n";
        return;
    }

    out << "Patient ID,Name,Age,Gender,Phone,Address,"
        << "Priority,Total Bill,Payment Status,"
        << "Check-ups,Treatments\n";

    for (Node* current = head; current != nullptr; current = current->next) {
        const Patient& p = current->data;

        ostringstream bill;
        bill << "$" << fixed << setprecision(2) << p.totalBill;

        out << p.id << ","
            << csvEscape(p.name) << ","
            << p.age << ","
            << csvEscape(p.gender) << ","
            << csvEscape("=\"" + p.phone + "\"") << ","
            << csvEscape(p.address) << ","
            << csvEscape(priorityName(p.priority)) << ","
            << csvEscape(bill.str()) << ","
            << csvEscape(p.billPaid ? "Paid" : "Unpaid") << ","
            << p.checkups.size() << ","
            << p.treatments.size() << "\n";
    }

    out.close();

    if (out.fail()) {
        cout << "ERROR: Failed to save the Excel report.\n";
    } else {
        cout << "\nExcel report updated successfully!\n";
        cout << "Total report location: " << fullPath.string() << "\n";
    }
}

// TODO: write all patient data to patients_data.txt, then export the CSV report
void HospitalSystem::saveToFile() const {
    ofstream out("patients_data.txt");

    if (!out) {
        cout << "Error: cannot open patients_data.txt for saving.\n";
        return;
    }

    // Each patient begins with the word PATIENT.
    for (Node* current = head; current != nullptr; current = current->next) {
        const Patient& p = current->data;

        out << "PATIENT "
            << p.id << ' '
            << quoted(p.name) << ' '
            << p.age << ' '
            << quoted(p.gender) << ' '
            << quoted(p.phone) << ' '
            << quoted(p.address) << ' '
            << p.priority << ' '
            << p.totalBill << ' '
            << p.billPaid << ' '
            << p.checkups.size() << '\n';

        for (const Checkup& c : p.checkups) {
            out << "CHECKUP "
                << quoted(c.date) << ' '
                << quoted(c.time) << ' '
                << quoted(c.note) << '\n';
        }

        out << "TREATMENTS " << p.treatments.size() << '\n';

        for (const Treatment& t : p.treatments) {
            out << "TREATMENT "
                << quoted(t.date) << ' '
                << quoted(t.symptoms) << ' '
                << quoted(t.treatmentInfo) << ' '
                << quoted(t.recommendation) << '\n';
        }
    }

    out.close();
    exportPatientsToCSV();
}

// TODO: read patients_data.txt and rebuild the linked list
void HospitalSystem::loadFromFile() {
    ifstream in("patients_data.txt");

    if (!in) {
        // It is normal for the file not to exist on the first run.
        return;
    }

    string recordType;

    while (in >> recordType) {
        if (recordType != "PATIENT") {
            cout << "Warning: unexpected data in patients_data.txt.\n";
            break;
        }

        Patient p;
        size_t checkupCount = 0;
        int paid = 0;

        if (!(in >> p.id
                 >> quoted(p.name)
                 >> p.age
                 >> quoted(p.gender)
                 >> quoted(p.phone)
                 >> quoted(p.address)
                 >> p.priority
                 >> p.totalBill
                 >> paid
                 >> checkupCount)) {
            cout << "Warning: could not read a patient record.\n";
            break;
        }

        p.billPaid = (paid != 0);

        bool recordOK = true;

        for (size_t i = 0; i < checkupCount; ++i) {
            Checkup c;
            string type;

            if (!(in >> type
                     >> quoted(c.date)
                     >> quoted(c.time)
                     >> quoted(c.note)) || type != "CHECKUP") {
                recordOK = false;
                break;
            }

            p.checkups.push_back(c);
        }

        if (!recordOK) {
            cout << "Warning: incomplete check-up data.\n";
            break;
        }

        size_t treatmentCount = 0;
        if (!(in >> recordType >> treatmentCount) ||
            recordType != "TREATMENTS") {
            cout << "Warning: could not read treatment count.\n";
            break;
        }

        for (size_t i = 0; i < treatmentCount; ++i) {
            Treatment t;
            string type;

            if (!(in >> type
                     >> quoted(t.date)
                     >> quoted(t.symptoms)
                     >> quoted(t.treatmentInfo)
                     >> quoted(t.recommendation)) ||
                type != "TREATMENT") {
                recordOK = false;
                break;
            }

            p.treatments.push_back(t);
        }

        if (!recordOK) {
            cout << "Warning: incomplete treatment data.\n";
            break;
        }

        appendPatient(p);
    }

    in.close();
}
