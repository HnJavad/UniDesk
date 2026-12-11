#include "UniversityError.h"

UniversityError::UniversityError(const std::string& msg) : m_message(msg) {}

const std::string& UniversityError::getMessage() const {
    return m_message;
}