#include "../core/UniversityError.h"
#include "../core/UniversitySystem.h"
#include <iostream>
#include <string>

static void printMenu() {
    std::cout << "\n=== SRTTU Lavizan - University Intake System (405) ===\n"
              << "1. Register Student\n"
              << "2. Confirm / Reject Student\n"
              << "3. Search & List Students\n"
              << "4. Build & Show Sections\n"
              << "5. Major Report\n"
              << "0. Exit\n"
              << "Select option: ";
}

static void handleRegister(UniversitySystem& sys) {
    std::string natId, fullName, phone;
    char gender = 'M';
    int rank = 0;
    int majorCode = 0;

    std::cout << "National ID (10 digits): ";
    std::getline(std::cin, natId);
    std::cout << "Full Name: ";
    std::getline(std::cin, fullName);
    std::cout << "Gender (M/F): ";
    std::cin >> gender;
    std::cin.ignore(1000, '\n');
    std::cout << "Phone (09xxxxxxxxx): ";
    std::getline(std::cin, phone);
    std::cout << "Konkoor Rank: ";
    std::cin >> rank;
    std::cout << "Major Code (11=Computer, 12=Electrical, 13=Mechanical): ";
    std::cin >> majorCode;
    std::cin.ignore(1000, '\n');

    Student s = sys.registerStudent(natId, fullName, gender, phone, rank, majorCode);
    std::cout << "Registered successfully:\n" << s << "\n";
}

static void handleConfirmOrReject(UniversitySystem& sys) {
    int sub = 0;
    std::string natId;

    std::cout << "1. Confirm Student\n2. Reject Student\nChoice: ";
    std::cin >> sub;
    std::cin.ignore(1000, '\n');
    std::cout << "Student National ID: ";
    std::getline(std::cin, natId);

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
    int sub = 0;
    std::cout << "1. Search by National ID\n2. List All Students\nChoice: ";
    std::cin >> sub;
    std::cin.ignore(1000, '\n');

    if (sub == 1) {
        std::string natId;
        std::cout << "National ID: ";
        std::getline(std::cin, natId);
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
        int choice = -1;
        std::cin >> choice;
        std::cin.ignore(1000, '\n');

        try {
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
                    throw UniversityError("Please choose a valid option (0-5).");
            }
        } catch (const UniversityError& e) {
            std::cout << "[Error] " << e.getMessage() << "\n";
        }
    }

    return 0;
}