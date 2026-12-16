#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H

#include <string>
#include "Student.h"
#include "Major.h"
#include "Section.h"

class UniversitySystem {
private:
    Major majors[3];
    Student students[100];
    int studentCount;

    Section sections[10];
    int sectionCount;

    bool isDigits(std::string s) const;
    int majorIndex(int code) const;

public:
    UniversitySystem();

    void registerStudent(std::string id, std::string name, char g,
                         std::string phone, int rank, int major);
    std::string confirmStudent(std::string id);
    void rejectStudent(std::string id);

    int findStudent(std::string id) const;   // returns index, or -1
    int getStudentCount() const;
    Student getStudent(int i) const;

    Major getMajor(int i) const;
    int countActive(int majorCode) const;
    int countConfirmed(int majorCode) const;
    double averageRank(int majorCode) const;
    int bestRank(int majorCode) const;

    void buildSections();
    int getSectionCount() const;
    Section getSection(int i) const;
};

#endif
