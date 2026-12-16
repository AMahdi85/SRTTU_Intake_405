#include "UniversityError.h"

UniversityError::UniversityError(std::string msg) {
    message = msg;
}

std::string UniversityError::getMessage() const {
    return message;
}
