#include "../core/UniversityError.h"
#include <iostream>

static void printMenu() {
    std::cout << "\n=== UniDesk - University Intake System for SRTTU (by JAmin) ===\n"
              << "0. Exit\n"
              << "Select option: ";
}

int main() {
    bool running = true;

    while (running) {
        printMenu();
        int choice = -1;
        std::cin >> choice;

        try {
            if (choice == 0) {
                running = false;
                std::cout << "bye!\n";
            } else {
                throw UniversityError("Invalid option.");
            }
        } catch (const UniversityError& e) {
            std::cout << "[Error] " << e.getMessage() << "\n";
        }
    }

    return 0;
}