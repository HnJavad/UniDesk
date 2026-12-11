#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <ostream>

enum Gender {
    Male,
    Female
};

enum Status {
    Registered,
    Confirmed,
    Rejected
};

class Student {
public:
    Student();
    Student(const std::string& nationalId,
            const std::string& fullName,
            Gender gender,
            const std::string& phone,
            int rank,
            int majorCode);

    const std::string& getNationalId() const;
    const std::string& getFullName() const;
    Gender getGender() const;
    const std::string& getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    const std::string& getStudentId() const;

    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);
    void setRank(int rank);
    void setStatus(Status status);
    void setStudentId(const std::string& studentId);
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    static std::string generateNextStudentId(int majorCode);
    friend std::ostream& operator<<(std::ostream& os, const Student& s);

    static std::string genderToString(Gender g);
    static std::string statusToString(Status s);

private:
    std::string m_nationalId;
    std::string m_fullName;
    Gender m_gender;
    std::string m_phone;
    int m_rank;
    int m_majorCode;
    Status m_status;
    std::string m_studentId;
    static int s_majorCounters[3]; // 0 -> 11, 1 -> 12, 2 -> 13
    static int majorCodeToSlot(int majorCode);
};

#endif