#include "UniversitySystem.h"
#include "UniversityError.h"
#include <cctype>

UniversitySystem::UniversitySystem() : m_studentCount(0) {
    m_majors[0] = Major(11, "Computer Engineering", 40);
    m_majors[1] = Major(12, "Electrical Engineering", 40);
    m_majors[2] = Major(13, "Mechanical Engineering", 30);
}

bool UniversitySystem::isAllDigits(const std::string& text) {
    if (text.empty())
        return false;
    for (size_t i = 0; i < text.size(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(text[i])))
            return false;
    }
    return true;
}

std::string UniversitySystem::trimText(const std::string& text) {
    size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start])))
        start++;
    size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1])))
        end--;
    return text.substr(start, end - start);
}

int UniversitySystem::findMajorIndex(int majorCode) const {
    for (int i = 0; i < MAJOR_COUNT; i++) {
        if (m_majors[i].getCode() == majorCode)
            return i;
    }
    return -1;
}

int UniversitySystem::findStudentIndexByNationalId(const std::string& nationalId) const {
    Student probe(nationalId, "", Male, "", 0, 11);
    for (int i = 0; i < m_studentCount; i++) {
        if (m_students[i] == probe)
            return i;
    }
    return -1;
}

int UniversitySystem::countActiveInMajor(int majorCode) const {
    int count = 0;
    for (int i = 0; i < m_studentCount; i++) {
        if (m_students[i].getMajorCode() == majorCode && m_students[i].getStatus() != Rejected)
            count++;
    }
    return count;
}

Student UniversitySystem::registerStudent(const std::string& nationalId,
                                          const std::string& fullName,
                                          char genderChar,
                                          const std::string& phone,
                                          int rank,
                                          int majorCode) {
    if (m_studentCount >= MAX_STUDENTS)
        throw UniversityError("Student storage is full (max 100 in Phase 1).");

    std::string cleanId = trimText(nationalId);
    std::string cleanName = trimText(fullName);
    std::string cleanPhone = trimText(phone);

    if (cleanId.size() != 10 || !isAllDigits(cleanId))
        throw UniversityError("National ID must be exactly 10 digits!");

    if (cleanName.empty() || cleanName.find(',') != std::string::npos)
        throw UniversityError("Full Name cannot be empty or contain comma.");

    char g = static_cast<char>(std::toupper(static_cast<unsigned char>(genderChar)));
    if (g != 'M' && g != 'F')
        throw UniversityError("Gender must be M or F.");

    if (cleanPhone.size() != 11 || !isAllDigits(cleanPhone) || cleanPhone.substr(0, 2) != "09")
        throw UniversityError("Phone number must be 11 digits starting with 09.");

    if (rank <= 0)
        throw UniversityError("Konkoor rank must be a positive integer.");

    int majorIdx = findMajorIndex(majorCode);
    if (majorIdx == -1)
        throw UniversityError("Invalid major code. Allowed: 11, 12, 13.");

    if (findStudentIndexByNationalId(cleanId) != -1)
        throw UniversityError("A student with national ID " + cleanId + " is already registered.");

    if (countActiveInMajor(majorCode) >= m_majors[majorIdx].getCapacity())
        throw UniversityError("Capacity for major " + std::to_string(majorCode) + " is full.");

    Gender gender = (g == 'M') ? Male : Female;
    Student created(cleanId, cleanName, gender, cleanPhone, rank, majorCode);
    m_students[m_studentCount] = created;
    m_studentCount++;
    return created;
}

std::string UniversitySystem::confirmStudent(const std::string& nationalId) {
    std::string cleanId = trimText(nationalId);
    int idx = findStudentIndexByNationalId(cleanId);
    if (idx == -1)
        throw UniversityError("No student found with national ID " + cleanId + ".");

    if (m_students[idx].getStatus() == Confirmed)
        throw UniversityError("Student is already confirmed with ID " + m_students[idx].getStudentId() + ".");

    if (m_students[idx].getStatus() == Rejected)
        throw UniversityError("Rejected students cannot be confirmed.");

    std::string newId = Student::generateNextStudentId(m_students[idx].getMajorCode());
    m_students[idx].setStudentId(newId);
    m_students[idx].setStatus(Confirmed);
    return newId;
}

void UniversitySystem::rejectStudent(const std::string& nationalId) {
    std::string cleanId = trimText(nationalId);
    int idx = findStudentIndexByNationalId(cleanId);
    if (idx == -1)
        throw UniversityError("No student found with national ID " + cleanId + ".");

    if (m_students[idx].getStatus() == Rejected)
        throw UniversityError("Student is already rejected.");

    m_students[idx].setStatus(Rejected);
}

int UniversitySystem::getStudentCount() const {
    return m_studentCount;
}

const Student& UniversitySystem::getStudentAt(int index) const {
    if (index < 0 || index >= m_studentCount)
        throw UniversityError("Student index out of range! ");
    return m_students[index];
}