#include "Major.h"

Major::Major() {
    code = 0;
    name = "";
    capacity = 0;
}

Major::Major(int c, std::string n, int cap) {
    code = c;
    name = n;
    capacity = cap;
}

int Major::getCode() const {
    return code;
}

std::string Major::getName() const {
    return name;
}

int Major::getCapacity() const {
    return capacity;
}
