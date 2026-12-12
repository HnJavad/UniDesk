#include "Section.h"
#include "UniversityError.h"

Section::Section() : m_sectionId(""), m_count(0) {}

Section::Section(const std::string& sectionId)
    : m_sectionId(sectionId), m_count(0) {}

const std::string& Section::getSectionId() const { return m_sectionId; }
int Section::getStudentCount() const { return m_count; }

const Student& Section::getStudentAt(int index) const {
    if (index < 0 || index >= m_count)
        throw UniversityError("Section student index out of range.");
    return m_members[index];
}

Section& Section::operator+=(const Student& student) {
    if (m_count >= MAX_CAPACITY)
        throw UniversityError("Section " + m_sectionId + " is already full.");

    m_members[m_count] = student;
    m_count++;
    return *this;
}