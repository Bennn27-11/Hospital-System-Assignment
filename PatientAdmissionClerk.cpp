#include "PatientAdmissionClerk.hpp"
#include <iostream>
#include <iomanip>
using namespace std;

// Constructor: Initialize empty queue
PatientQueue::PatientQueue() {
    front = nullptr;
    rear = nullptr;
    patientCount = 0;
    nextPatientID = 1001;  // Starting ID from 1001
}

// Destructor: Clean up all patients in queue
PatientQueue::~PatientQueue() {
    while (!isEmpty()) {
        Patient* temp = front;
        front = front->next;
        delete temp;
    }
}

// Check if queue is empty
bool PatientQueue::isEmpty() {
    return front == nullptr;
}

// Get current patient count
int PatientQueue::getPatientCount() {
    return patientCount;
}

// Admit a new patient 
void PatientQueue::admitPatient(string name, string conditionType) {
    // Create new patient with auto-generated ID
    Patient* newPatient = new Patient(nextPatientID, name, conditionType);
    
    // If queue is empty, new patient becomes both front and rear
    if (isEmpty()) {
        front = rear = newPatient;
    } 
    // Otherwise, add to the rear of the queue
    else {
        rear->next = newPatient;
        rear = newPatient;
    }
    
    patientCount++;
    cout << "\nPatient admitted successfully!" << endl;
    cout << "Patient ID: " << nextPatientID << endl;
    cout << "Name: " << name << endl;
    cout << "Condition: " << conditionType << endl;
    
    nextPatientID++;  // Increment for next patient
}

// Discharge the earliest admitted patient (dequeue operation)
void PatientQueue::dischargePatient() {
    // Check if queue is empty
    if (isEmpty()) {
        cout << "\nNo patients in queue to discharge!" << endl;
        return;
    }
    
    // Store patient information before discharge
    Patient* temp = front;
    int dischargedID = temp->patientID;
    string dischargedName = temp->name;
    
    // Move front pointer to next patient
    front = front->next;
    
    // If queue becomes empty, reset rear pointer
    if (front == nullptr) {
        rear = nullptr;
    }
    
    // Delete the discharged patient
    delete temp;
    patientCount--;
    
    cout << "\nPatient discharged successfully!" << endl;
    cout << "Discharged Patient ID: " << dischargedID << endl;
    cout << "Discharged Patient Name: " << dischargedName << endl;
}

// Display all patients in the queue
void PatientQueue::viewPatientQueue() {
    // Check if queue is empty
    if (isEmpty()) {
        cout << "\nNo patients in queue." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "        PATIENT QUEUE STATUS" << endl;
    cout << "========================================" << endl;
    cout << "Total Patients Waiting: " << patientCount << endl;
    cout << "----------------------------------------" << endl;
    cout << left << setw(12) << "Patient ID" 
         << setw(20) << "Name" 
         << setw(20) << "Condition" << endl;
    cout << "----------------------------------------" << endl;
    
    // Traverse the queue and display each patient
    Patient* current = front;
    int position = 1;
    while (current != nullptr) {
        cout << left << setw(12) << current->patientID
             << setw(20) << current->name
             << setw(20) << current->conditionType << endl;
        current = current->next;
        position++;
    }
    
    cout << "========================================" << endl;
}

// Patient Admission Clerk Menu Function
void patientAdmissionClerkMenu() {
    PatientQueue patientQueue;
    int choice;
    string name, condition;
    
    do {
        // Display sub-menu
        cout << "\n=======================================" << endl;
        cout << "     PATIENT ADMISSION CLERK" << endl;
        cout << "=======================================" << endl;
        cout << "1. Admit Patient" << endl;
        cout << "2. Discharge Patient" << endl;
        cout << "3. View Patient Queue" << endl;
        cout << "4. Back to Main Menu" << endl;
        cout << "=======================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Input validation
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input! Please enter a number between 1-4." << endl;
            continue;
        }
        
        switch (choice) {
            case 1:  // Admit Patient
                cout << "\n--- Admit New Patient ---" << endl;
                cin.ignore();  // Clear newline from previous input
                cout << "Enter Patient Name: ";
                getline(cin, name);
                cout << "Enter Condition Type: ";
                getline(cin, condition);
                patientQueue.admitPatient(name, condition);
                break;
                
            case 2:  // Discharge Patient
                patientQueue.dischargePatient();
                break;
                
            case 3:  // View Patient Queue
                patientQueue.viewPatientQueue();
                break;
                
            case 4:  // Back to Main Menu
                cout << "\nReturning to Main Menu" << endl;
                break;
                
            default:
                cout << "\nInvalid choice! Please enter a number between 1-4." << endl;
        }
        
    } while (choice != 4);
}