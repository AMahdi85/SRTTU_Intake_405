#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major {
private:
    int code;
    std::string name;
    int capacity;

public:
    Major();
    Major(int c, std::string n, int cap);

    int getCode() const;
    std::string getName() const;
    int getCapacity() const;
};

#endif
