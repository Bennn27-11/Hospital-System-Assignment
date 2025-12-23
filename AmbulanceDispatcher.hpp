#ifndef AMBULANCEDISPATCHER_HPP
#define AMBULANCEDISPATCHER_HPP

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// ANSI COLOR CODES
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define RESET   "\033[0m"

// Ambulance Structure
struct Ambulance {
    string ambulanceID;
    string driverName;
    string status;

    Ambulance();
    Ambulance(string id, string driver);
};

// Circular Queue Class
class CircularQueue {
private:
    Ambulance* queue;     // dynamic array for circular queue
    int front, rear;      // queue pointers
    int capacity;         // max size
    int count;            // current size

public:
    CircularQueue(int size = 10);
    ~CircularQueue();

    bool isFull();
    bool isEmpty();
    int size();

    bool enqueue(Ambulance amb);
    bool dequeue(Ambulance& amb);

    bool rotate();        // rotation logic
    void display();       // show full schedule

    bool containsID(const string& id);   // check duplicate ID
    Ambulance* searchByID(const string& id); // search function

    Ambulance getFront();
};

// Dispatcher Class
class AmbulanceDispatcher {
private:
    CircularQueue* schedule;

    string getNonEmptyInput(string label); // safe input

public:
    AmbulanceDispatcher(int maxAmbulances = 10);
    ~AmbulanceDispatcher();

    void registerAmbulance();
    void rotateAmbulanceShift();
    void displayAmbulanceSchedule();
    void searchAmbulance();

    void displayMenu();
    void run();
};

#endif
