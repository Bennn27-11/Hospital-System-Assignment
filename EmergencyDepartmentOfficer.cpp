#include "EmergencyDepartmentOfficer.hpp"
#include "EmergencyPriorityQueue.hpp"
#include <iostream>
#include <limits>
#include <string>
#include <cctype>   // for isdigit

// -------- input helpers --------
static int readIntSafe(const char* prompt) {
    int x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) return x;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number. Try again.\n";
    }
}

static void readLineSafe(const char* prompt, std::string& out) {
    std::cout << prompt;
    std::getline(std::cin, out);
    if (out.empty()) {
        // if a leftover newline was in the buffer, read again
        std::getline(std::cin, out);
    }
}

// Allow only non-empty strings with NO digits for emergency type
static bool isValidEmergencyType(const std::string& type) {
    if (type.empty()) return false;
    for (char c : type) {
        if (std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

// ---------------- menu ----------------
void role3Menu() {
    EmergencyPriorityQueue pq;         // in-memory case list (priority queue)
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n=== EMERGENCY DEPARTMENT (Role 3) ===\n"
                  << "1. Log Emergency Case\n"
                  << "2. Process Most Critical Case\n"
                  << "3. View Pending Cases (by priority)\n"
                  << "4. Peek Most Critical (no remove)\n"
                  << "5. Clear ALL Cases\n"
                  << "0. Back / Exit\n"
                  << "Select: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // flush EOL

        if (choice == 1) {
            std::string name, type;
            int prio = 0;
            readLineSafe("Patient name: ", name);

            // validate emergency type (no digits allowed)
            while (true) {
                readLineSafe("Emergency type: ", type);
                if (!isValidEmergencyType(type)) {
                    std::cout << "Invalid input. Type must not contain numbers. Try again.\n";
                } else break;
            }

            prio = readIntSafe("Priority (higher = more critical, e.g., 1..10): ");
            pq.push(name, type, prio);
            std::cout << ">> Case logged.\n";
        }
        else if (choice == 2) {
            if (pq.isEmpty()) {
                std::cout << ">> No cases to process.\n";
                continue;
            }

            EmergencyCase top = pq.popMax();
            std::cout << ">> PROCESSING: [" << top.priority << "] "
                      << top.name << " - " << top.type << "\n";
            std::cout << ">> Case Successfully Processed\n";
        }
        else if (choice == 3) {
            pq.printAllByPriority(std::cout);
        }
        else if (choice == 4) {
            if (pq.isEmpty()) { std::cout << ">> No cases.\n"; continue; }
            EmergencyCase top = pq.peekMax();
            std::cout << ">> MOST CRITICAL: [" << top.priority << "] "
                      << top.name << " - " << top.type << "\n";
        }
        else if (choice == 5) {
            pq.clear();
            std::cout << ">> All cases cleared.\n";
        }
        else if (choice == 0) {
            std::cout << "Leaving Role 3 menu.\n";
        }
        else {
            std::cout << "Invalid option.\n";
        }
    }
}
