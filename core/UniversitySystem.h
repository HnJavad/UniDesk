#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include "Major.h"
#include "Section.h"
#include "Student.h"
#include <string>

class UniversitySystem {
public:
    static const int MAJOR_COUNT = 3;
    static const int MAX_STUDENTS = 100;

    UniversitySystem();

    Student registerStudent(const std::string& nationalId,
                            const std::string& fullName,
                            char genderChar,
                            const std::string& phone,
                            int rank,
                            int majorCode);
                        
    std::string confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);

    const Student& searchByNationalId(const std::string& nationalId) const;
    std::string buildAllSectionsReport() const;

    std::string buildMajorReport() const;

    int getStudentCount() const;
    const Student& getStudentAt(int index) const;

private:
    Major m_majors[MAJOR_COUNT];
    Student m_students[MAX_STUDENTS];
    int m_studentCount;

    int findMajorIndex(int majorCode) const;
    int findStudentIndexByNationalId(const std::string& nationalId) const;
    int countActiveInMajor(int majorCode) const;
    static bool isAllDigits(const std::string& text);
    static std::string trimText(const std::string& text);
};

#endif