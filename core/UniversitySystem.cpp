#include "UniversitySystem.h"
#include "UniversityError.h"
#include <cmath>

using namespace std;

UniversitySystem::UniversitySystem() {
    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
    studentCount = 0;
    sectionCount = 0;
}

// true if s is not empty and every character is a digit
bool UniversitySystem::isDigits(string s) const {
    if (s.length() == 0)
        return false;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }
    return true;
}

// 11 -> 0, 12 -> 1, 13 -> 2, anything else -> -1
int UniversitySystem::majorIndex(int code) const {
    for (int i = 0; i < 3; i++) {
        if (majors[i].getCode() == code)
            return i;
    }
    return -1;
}

void UniversitySystem::registerStudent(string id, string name, char g,
                                       string phone, int rank, int major) {
    if (id.length() != 10 || !isDigits(id))
        throw UniversityError("National ID must be exactly 10 digits.");

    if (findStudent(id) != -1)
        throw UniversityError("This national ID is already registered.");

    if (name == "")
        throw UniversityError("Name cannot be empty.");

    for (int i = 0; i < name.length(); i++) {
        if (name[i] == ',')
            throw UniversityError("Name cannot contain a comma.");
    }

    Gender gender;
    if (g == 'M' || g == 'm')
        gender = MALE;
    else if (g == 'F' || g == 'f')
        gender = FEMALE;
    else
        throw UniversityError("Gender must be M or F.");

    if (phone.length() != 11 || !isDigits(phone) || phone[0] != '0' || phone[1] != '9')
        throw UniversityError("Phone must be 11 digits and start with 09.");

    if (rank <= 0)
        throw UniversityError("Rank must be a positive number.");

    int m = majorIndex(major);
    if (m == -1)
        throw UniversityError("Major code must be 11, 12 or 13.");

    if (countActive(major) >= majors[m].getCapacity())
        throw UniversityError("This major is full.");

    if (studentCount >= 100)
        throw UniversityError("The system is full (100 students).");

    students[studentCount] = Student(id, name, gender, phone, rank, major);
    studentCount++;
}

string UniversitySystem::confirmStudent(string id) {
    int i = findStudent(id);
    if (i == -1)
        throw UniversityError("Student not found.");
    if (students[i].getStatus() != REGISTERED)
        throw UniversityError("Only registered students can be confirmed.");

    int major = students[i].getMajorCode();
    int m = majorIndex(major);
    int number = Student::nextNumber[m];
    Student::nextNumber[m]++;

    // make the number 3 digits: 1 -> 001, 25 -> 025
    string numberText = to_string(number);
    if (number < 10)
        numberText = "00" + numberText;
    else if (number < 100)
        numberText = "0" + numberText;

    string studentId = "405" + to_string(major) + numberText;

    students[i].setStudentId(studentId);
    students[i].setStatus(CONFIRMED);
    return studentId;
}

void UniversitySystem::rejectStudent(string id) {
    int i = findStudent(id);
    if (i == -1)
        throw UniversityError("Student not found.");
    if (students[i].getStatus() == REJECTED)
        throw UniversityError("This student is already rejected.");

    students[i].setStatus(REJECTED);
}

int UniversitySystem::findStudent(string id) const {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getNationalId() == id)
            return i;
    }
    return -1;
}

int UniversitySystem::getStudentCount() const {
    return studentCount;
}

Student UniversitySystem::getStudent(int i) const {
    return students[i];
}

Major UniversitySystem::getMajor(int i) const {
    return majors[i];
}

// registered + confirmed (rejected students don't take a seat)
int UniversitySystem::countActive(int majorCode) const {
    int count = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getMajorCode() == majorCode && students[i].getStatus() != REJECTED)
            count++;
    }
    return count;
}

int UniversitySystem::countConfirmed(int majorCode) const {
    int count = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getMajorCode() == majorCode && students[i].getStatus() == CONFIRMED)
            count++;
    }
    return count;
}

double UniversitySystem::averageRank(int majorCode) const {
    int sum = 0;
    int count = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getMajorCode() == majorCode && students[i].getStatus() == CONFIRMED) {
            sum += students[i].getRank();
            count++;
        }
    }
    if (count == 0)
        return 0;
    return (double)sum / count;
}

int UniversitySystem::bestRank(int majorCode) const {
    int best = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getMajorCode() == majorCode && students[i].getStatus() == CONFIRMED) {
            if (best == 0 || students[i].getRank() < best)
                best = students[i].getRank();
        }
    }
    return best;
}

void UniversitySystem::buildSections() {
    sectionCount = 0;

    for (int m = 0; m < 3; m++) {
        int code = majors[m].getCode();

        // 1. put the confirmed students of this major in a temp array
        Student temp[100];
        int count = 0;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].getMajorCode() == code && students[i].getStatus() == CONFIRMED) {
                temp[count] = students[i];
                count++;
            }
        }

        if (count == 0)
            continue;

        // 2. bubble sort by rank
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - 1 - i; j++) {
                if (temp[j + 1] < temp[j]) {
                    Student t = temp[j];
                    temp[j] = temp[j + 1];
                    temp[j + 1] = t;
                }
            }
        }

        // 3. how many sections we need
        int groups = ceil(count / 20.0);

        // 4. make the sections: 11-A, 11-B, ...
        int first = sectionCount;
        for (int g = 0; g < groups; g++) {
            char letter = 'A' + g;
            sections[sectionCount] = Section(to_string(code) + "-" + letter);
            sectionCount++;
        }

        // 5. give students out one by one: A, B, A, B, ...
        for (int i = 0; i < count; i++) {
            sections[first + i % groups] += temp[i];
        }
    }
}

int UniversitySystem::getSectionCount() const {
    return sectionCount;
}

Section UniversitySystem::getSection(int i) const {
    return sections[i];
}
