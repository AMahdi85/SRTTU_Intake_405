#include "Student.h"

int Student::nextNumber[3] = {1, 1, 1};

Student::Student() {
    nationalId = "";
    fullName = "";
    gender = MALE;
    phone = "";
    rank = 0;
    majorCode = 0;
    status = REGISTERED;
    studentId = "";
}

Student::Student(std::string id, std::string name, Gender g, std::string ph, int r, int major) {
    nationalId = id;
    fullName = name;
    gender = g;
    phone = ph;
    rank = r;
    majorCode = major;
    status = REGISTERED;
    studentId = "";
}

std::string Student::getNationalId() const { return nationalId; }
std::string Student::getFullName() const { return fullName; }
Gender Student::getGender() const { return gender; }
std::string Student::getPhone() const { return phone; }
int Student::getRank() const { return rank; }
int Student::getMajorCode() const { return majorCode; }
Status Student::getStatus() const { return status; }
std::string Student::getStudentId() const { return studentId; }

void Student::setStatus(Status s) {
    status = s;
}

void Student::setStudentId(std::string id) {
    studentId = id;
}

// two students are the same if they have the same national ID
bool Student::operator==(const Student& other) const {
    return nationalId == other.nationalId;
}

// smaller rank is better
bool Student::operator<(const Student& other) const {
    return rank < other.rank;
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
    if (s.studentId == "")
        out << "[--------] ";
    else
        out << "[" << s.studentId << "] ";

    out << s.fullName;

    if (s.gender == MALE)
        out << " (M)";
    else
        out << " (F)";

    out << " | Major: " << s.majorCode << " | Rank: " << s.rank << " | ";

    if (s.status == REGISTERED)
        out << "Registered";
    else if (s.status == CONFIRMED)
        out << "Confirmed";
    else
        out << "Rejected";

    return out;
}
