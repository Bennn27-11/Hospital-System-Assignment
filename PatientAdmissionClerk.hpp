#ifndef PATIENTADMISSIONCLERK_HPP
#define PATIENTADMISSIONCLERK_HPP

#include <string>
using namespace std;

// Patient structure to store patient information
struct Patient {
    int patientID;
    string name;
    string conditionType;
    Patient* next;  // Pointer to next patient in queue
    
    // Constructor
    Patient(int id, string n, string condition) {
        patientID = id;
        name = n;
        conditionType = condition;
        next = nullptr;
    }
};

// Queue class for managing patients (FIFO - First In First Out)
class PatientQueue {
private:
    Patient* front;     // Points to the first patient in queue
    Patient* rear;      // Points to the last patient in queue
    int patientCount;   // Total number of patients in queue
    int nextPatientID;  // Auto-increment ID for new patients
    
public:
    // Constructor
    PatientQueue();
    
    // Destructor
    ~PatientQueue();
    
    // Check if queue is empty
    bool isEmpty();
    
    // Admit a new patient (enqueue)
    void admitPatient(string name, string conditionType);
    
    // Discharge the earliest admitted patient (dequeue)
    void dischargePatient();
    
    // Display all patients in the queue
    void viewPatientQueue();
    
    // Get current patient count
    int getPatientCount();
};

// Function to display Patient Admission Clerk menu
void patientAdmissionClerkMenu();

#endif