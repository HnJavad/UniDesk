#ifndef UNIVERSITY_ERROR_H
#define UNIVERSITY_ERROR_H

#include <string>

class UniversityError {
public:
    explicit UniversityError(const std::string& msg);
    const std::string& getMessage() const;

private:
    std::string m_message;
};

#endif