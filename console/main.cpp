#include <cstdlib>
#include <iostream>
#include <string>
#include "../core/UniversitySystem.h"
#include "../core/UniversityError.h"

using namespace std;

// reads a number; if the user types letters, asks again instead of crashing
int readInt() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof())   // input closed (Ctrl+Z / Ctrl+D)
            exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

// reads a whole line (so names with spaces work)
string readText() {
    string s;
    getline(cin, s);
    return s;
}

void registerStudent(UniversitySystem& sys) {
    cout << "National ID: ";
    string id = readText();
    cout << "Full name: ";
    string name = readText();
    cout << "Gender (M/F): ";
    string g = readText();
    cout << "Phone: ";
    string phone = readText();
    cout << "Rank: ";
    int rank = readInt();
    cout << "Major code (11, 12, 13): ";
    int major = readInt();

    char gender = ' ';
    if (g.length() == 1)
        gender = g[0];

    sys.registerStudent(id, name, gender, phone, rank, major);
    cout << "Student registered.\n";
}

void confirmOrReject(UniversitySystem& sys) {
    cout << "1. Confirm\n2. Reject\nChoice: ";
    int choice = readInt();
    cout << "National ID: ";
    string id = readText();

    if (choice == 1) {
        string studentId = sys.confirmStudent(id);
        cout << "Confirmed. Student ID: " << studentId << "\n";
    } else if (choice == 2) {
        sys.rejectStudent(id);
        cout << "Student rejected.\n";
    } else {
        cout << "Wrong choice.\n";
    }
}

void listOrSearch(UniversitySystem& sys) {
    cout << "1. Show all\n2. Search by national ID\nChoice: ";
    int choice = readInt();

    if (choice == 1) {
        if (sys.getStudentCount() == 0)
            cout << "No students yet.\n";
        for (int i = 0; i < sys.getStudentCount(); i++)
            cout << sys.getStudent(i) << "\n";
    } else if (choice == 2) {
        cout << "National ID: ";
        string id = readText();
        int i = sys.findStudent(id);
        if (i == -1)
            cout << "Student not found.\n";
        else
            cout << sys.getStudent(i) << "\n";
    } else {
        cout << "Wrong choice.\n";
    }
}

void showSections(UniversitySystem& sys) {
    sys.buildSections();
    if (sys.getSectionCount() == 0) {
        cout << "No confirmed students yet.\n";
        return;
    }
    for (int i = 0; i < sys.getSectionCount(); i++) {
        Section sec = sys.getSection(i);
        cout << "\nSection " << sec.getId() << " (" << sec.getCount() << " students)\n";
        for (int j = 0; j < sec.getCount(); j++)
            cout << "  " << sec.getStudent(j) << "\n";
    }
}

void majorReport(UniversitySystem& sys) {
    for (int i = 0; i < 3; i++) {
        Major m = sys.getMajor(i);
        int code = m.getCode();
        cout << "\n" << code << " - " << m.getName() << "\n";
        cout << "  Seats used: " << sys.countActive(code) << "/" << m.getCapacity() << "\n";
        cout << "  Confirmed: " << sys.countConfirmed(code) << "\n";
        if (sys.countConfirmed(code) > 0) {
            cout << "  Average rank: " << sys.averageRank(code) << "\n";
            cout << "  Best rank: " << sys.bestRank(code) << "\n";
        }
    }
}

int main() {
    UniversitySystem sys;
    int choice = -1;

    while (choice != 0) {
        cout << "\n=== SRTTU Lavizan - University Intake System (405) ===\n";
        cout << "1. Student Register\n";
        cout << "2. Student Confirm / Reject\n";
        cout << "3. Students List & Search\n";
        cout << "4. Sections Build & Show\n";
        cout << "5. Major Report\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        choice = readInt();

        try {
            if (choice == 1)
                registerStudent(sys);
            else if (choice == 2)
                confirmOrReject(sys);
            else if (choice == 3)
                listOrSearch(sys);
            else if (choice == 4)
                showSections(sys);
            else if (choice == 5)
                majorReport(sys);
            else if (choice != 0)
                cout << "Wrong choice.\n";
        } catch (UniversityError e) {
            cout << "Error: " << e.getMessage() << "\n";
        }
    }

    cout << "Bye!\n";
    return 0;
}
