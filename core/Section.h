#ifndef SECTION_H
#define SECTION_H

#include "Student.h"
#include <string>

class Section {
public:
    static const int MAX_CAPACITY = 20;

    Section();
    explicit Section(const std::string& sectionId);

    const std::string& getSectionId() const;
    int getStudentCount() const;
    const Student& getStudentAt(int index) const;

    Section& operator+=(const Student& student);

private:
    std::string m_sectionId;
    Student m_members[MAX_CAPACITY];
    int m_count;
};

#endif