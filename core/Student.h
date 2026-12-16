#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>

enum Gender { MALE, FEMALE };
enum Status { REGISTERED, CONFIRMED, REJECTED };

class Student {
private:
    std::string nationalId;
    std::string fullName;
    Gender gender;
    std::string phone;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;

public:
    // next serial number for each major (index 0 = 11, 1 = 12, 2 = 13)
    static int nextNumber[3];

    Student();
    Student(std::string id, std::string name, Gender g, std::string ph, int r, int major);

    std::string getNationalId() const;
    std::string getFullName() const;
    Gender getGender() const;
    std::string getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;

    void setStatus(Status s);
    void setStudentId(std::string id);

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Student& s);
};

#endif
