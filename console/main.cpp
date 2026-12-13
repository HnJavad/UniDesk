#include "../core/UniversityError.h"
#include "../core/UniversitySystem.h"
#include <iostream>
#include <sstream>
#include <string>

static std::string readLinePrompt(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
        return "";
    return line;
}

static int readIntPrompt(const std::string& prompt) {
    std::string line = readLinePrompt(prompt);
    std::istringstream iss(line);
    int value = 0;
    char extra = '\0';
    if (!(iss >> value) || (iss >> extra))
        throw UniversityError("Expected a valid integer value.");
    return value;
}

static char readCharPrompt(const std::string& prompt) {
    std::string line = readLinePrompt(prompt);
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] != ' ' && line[i] != '\t')
            return line[i];
    }
    return '\0';
}

static void printMenu() {
    std::cout << "\n=== SRTTU Lavizan - University Intake System (405) ===\n"
              << "1. Register Student\n"
              << "2. Confirm / Reject Student\n"
              << "3. Search & List Students\n"
              << "4. Build & Show Sections\n"
              << "5. Major Report\n"
              << "0. Exit\n";
}

static void handleRegister(UniversitySystem& sys) {
    std::string natId = readLinePrompt("National ID (10 digits): ");
    std::string fullName = readLinePrompt("Full Name: ");
    char gender = readCharPrompt("Gender (M/F): ");
    std::string phone = readLinePrompt("Phone (09xxxxxxxxx): ");
    int rank = readIntPrompt("Konkoor Rank: ");
    std::cout << "Available Majors: 11 (Computer), 12 (Electrical), 13 (Mechanical)\n";
    int majorCode = readIntPrompt("Major Code: ");

    Student s = sys.registerStudent(natId, fullName, gender, phone, rank, majorCode);
    std::cout << "Registered successfully:\n" << s << "\n";
}

static void handleConfirmOrReject(UniversitySystem& sys) {
    std::cout << "1. Confirm Student\n2. Reject Student\n";
    int sub = readIntPrompt("Choice: ");
    std::string natId = readLinePrompt("Student National ID: ");

    if (sub == 1) {
        std::string sid = sys.confirmStudent(natId);
        std::cout << "Student confirmed. Assigned Student ID: " << sid << "\n";
    } else if (sub == 2) {
        sys.rejectStudent(natId);
        std::cout << "Student rejected and major capacity freed.\n";
    } else {
        throw UniversityError("Invalid sub-option.");
    }
}

static void handleSearchAndList(const UniversitySystem& sys) {
    std::cout << "1. Search by National ID\n2. List All Students\n";
    int sub = readIntPrompt("Choice: ");

    if (sub == 1) {
        std::string natId = readLinePrompt("National ID: ");
        const Student& s = sys.searchByNationalId(natId);
        std::cout << s << "\n";
        std::cout << "  Phone: " << s.getPhone() << "\n";
    } else if (sub == 2) {
        int count = sys.getStudentCount();
        if (count == 0) {
            std::cout << "No students registered yet.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            std::cout << (i + 1) << ". " << sys.getStudentAt(i) << "\n";
        }
    } else {
        throw UniversityError("Invalid sub-option.");
    }
}

int main() {
    UniversitySystem system;
    bool running = true;

    while (running) {
        printMenu();
        try {
            int choice = readIntPrompt("Select option: ");
            switch (choice) {
                case 1:
                    handleRegister(system);
                    break;
                case 2:
                    handleConfirmOrReject(system);
                    break;
                case 3:
                    handleSearchAndList(system);
                    break;
                case 4:
                    std::cout << system.buildAllSectionsReport();
                    break;
                case 5:
                    std::cout << system.buildMajorReport();
                    break;
                case 0:
                    running = false;
                    std::cout << "Goodbye!\n";
                    break;
                default:
                    std::cout << "[Error] Please choose a valid option (0-5).\n";
                    break;
            }
        } catch (const UniversityError& e) {
            std::cout << "[Error] " << e.getMessage() << "\n";
        }
    }

    return 0;
}