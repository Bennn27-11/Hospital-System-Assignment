/**
 * README: I have change the filenames while combining everyone's work, but in the recording the filename will be different due to everyone is recording individually
 * README: To compile the work, just enter this (line 4) into the terminal.
 * g++ main.cpp PatientAdmissionClerk.cpp MedicalSupplyManager.cpp EmergencyDepartmentOfficer.cpp EmergencyPriorityQueue.cpp AmbulanceDispatcher.cpp -o hospital_system
 * After that, enter hospital_system
 * README: Workload breakdown
 * 1. Patient Admission Clerk - Chong Kah Heng TP080938
 * 2. Medical Supply Manager - Lee Yung Cee TP080674
 * 3. Emergency Department Officer - Muhammad Muneeb Siddiqui TP080980
 * 4. Ambulance Dispatcher - Chen TianSheng TP073854
 */


#include <iostream>
#include "PatientAdmissionClerk.hpp"
#include "MedicalSupplyManager.hpp"
#include "EmergencyDepartmentOfficer.hpp"  
#include "AmbulanceDispatcher.hpp"        
using namespace std;

// Function to display the main menu
void displayMainMenu() {
    cout << "\n============================================" << endl;
    cout << "   HOSPITAL PATIENT CARE MANAGEMENT SYSTEM" << endl;
    cout << "============================================" << endl;
    cout << "1. Patient Admission Clerk" << endl;
    cout << "2. Medical Supply Manager" << endl;
    cout << "3. Emergency Department Officer" << endl;
    cout << "4. Ambulance Dispatcher" << endl;
    cout << "5. Exit System" << endl;
    cout << "============================================" << endl;
    cout << "Enter your choice: ";
}

int main() {
    int mainChoice;
    
    cout << "\n*** Welcome to Hospital Patient Care Management System ***" << endl;
    
    do {
        displayMainMenu();
        cin >> mainChoice;
        
        // Input validation: Check if input is valid
        if (cin.fail()) {
            cin.clear();  // Clear error flag
            cin.ignore(10000, '\n');  // Discard invalid input
            cout << "\nInvalid input! Please enter a number between 1-5." << endl;
            continue;
        }
        
        // Process user choice
        switch (mainChoice) {
            case 1:  // Patient Admission Clerk
                patientAdmissionClerkMenu();
                break;
                
            case 2:  // Medical Supply Manager
                medicalSupplyManagerMenu();
                break;
                
            case 3:  // Emergency Department Officer
                role3Menu();  // Call Role 3 function
                break;
                
            case 4:  // Ambulance Dispatcher
                {
                    AmbulanceDispatcher dispatcher(10);  // Create dispatcher with capacity of 10
                    dispatcher.run();  // Call Role 4 function
                }
                break;
                
            case 5:  // Exit System
                cout << "\n============================================" << endl;
                cout << "  Thank you for using the Hospital System!" << endl;
                cout << "============================================" << endl;
                break;
                
            default:  // Invalid choice
                cout << "\nInvalid choice! Please enter a number between 1-5." << endl;
        }
        
    } while (mainChoice != 5);
    
    return 0;
}