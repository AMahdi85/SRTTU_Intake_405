#include "Section.h"
#include "UniversityError.h"

Section::Section() {
    id = "";
    count = 0;
}

Section::Section(std::string sectionId) {
    id = sectionId;
    count = 0;
}

std::string Section::getId() const {
    return id;
}

int Section::getCount() const {
    return count;
}

Student Section::getStudent(int i) const {
    return list[i];
}

Section& Section::operator+=(const Student& s) {
    if (count >= 20)
        throw UniversityError("Section " + id + " is full.");
    list[count] = s;
    count++;
    return *this;
}
