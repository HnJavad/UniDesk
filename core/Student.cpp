#include "Student.h"
#include "UniversityError.h"
#include <iomanip>
#include <sstream>

int Student::s_majorCounters[3] = {0, 0, 0};

Student::Student()
    : m_nationalId(""), m_fullName(""), m_gender(Male),
      m_phone(""), m_rank(0), m_majorCode(11),
      m_status(Registered), m_studentId("") {}

Student::Student(const std::string& nationalId,
                 const std::string& fullName,
                 Gender gender,
                 const std::string& phone,
                 int rank,
                 int majorCode)
    : m_nationalId(nationalId), m_fullName(fullName), m_gender(gender),
      m_phone(phone), m_rank(rank), m_majorCode(majorCode),
      m_status(Registered), m_studentId("") {}

const std::string& Student::getNationalId() const { return m_nationalId; }
const std::string& Student::getFullName() const { return m_fullName; }
Gender Student::getGender() const { return m_gender; }
const std::string& Student::getPhone() const { return m_phone; }
int Student::getRank() const { return m_rank; }
int Student::getMajorCode() const { return m_majorCode; }
Status Student::getStatus() const { return m_status; }
const std::string& Student::getStudentId() const { return m_studentId; }

void Student::setFullName(const std::string& fullName) { m_fullName = fullName; }
void Student::setPhone(const std::string& phone) { m_phone = phone; }
void Student::setRank(int rank) { m_rank = rank; }
void Student::setStatus(Status status) { m_status = status; }
void Student::setStudentId(const std::string& studentId) { m_studentId = studentId; }

std::string Student::genderToString(Gender g) {
    return (g == Male) ? "M" : "F";
}

std::string Student::statusToString(Status s) {
    if (s == Registered) return "Registered";
    if (s == Confirmed) return "Confirmed";
    return "Rejected";
}

bool Student::operator==(const Student& other) const {
    return m_nationalId == other.m_nationalId;
}

bool Student::operator<(const Student& other) const {
    if (m_rank != other.m_rank)
        return m_rank < other.m_rank;
    return m_nationalId < other.m_nationalId;
}

int Student::majorCodeToSlot(int majorCode) {
    if (majorCode == 11) return 0;
    if (majorCode == 12) return 1;
    if (majorCode == 13) return 2;
    return -1;
}

std::string Student::generateNextStudentId(int majorCode) {
    int slot = majorCodeToSlot(majorCode);
    if (slot == -1)
        throw UniversityError("Unknown major code for student ID generation.");

    s_majorCounters[slot]++;
    std::ostringstream oss;
    oss << "405" << majorCode << std::setw(3) << std::setfill('0') << s_majorCounters[slot];
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const Student& s) {
    std::string idText = s.m_studentId.empty() ? "--------" : s.m_studentId;
    os << "[" << idText << "] "
       << s.m_fullName << " (" << Student::genderToString(s.m_gender) << ") | "
       << "Major: " << s.m_majorCode << " | "
       << "Rank: " << s.m_rank << " | "
       << Student::statusToString(s.m_status);
    return os;
}