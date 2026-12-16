#ifndef SECTION_H
#define SECTION_H

#include <string>
#include "Student.h"

class Section {
private:
    std::string id;
    Student list[20];
    int count;

public:
    Section();
    Section(std::string sectionId);

    std::string getId() const;
    int getCount() const;
    Student getStudent(int i) const;

    Section& operator+=(const Student& s);
};

#endif
