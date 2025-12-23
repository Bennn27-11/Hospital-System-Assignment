#ifndef EMERGENCY_PRIORITY_QUEUE_HPP
#define EMERGENCY_PRIORITY_QUEUE_HPP

#include <string>
#include <iostream>

struct EmergencyCase {
    int id;                 // running ID for display/debug
    std::string name;       // patient name
    std::string type;       // emergency type
    int priority;           // higher = more critical (e.g., 1..10)
    long long arrivalSeq;   // FIFO tie-break for same priority
};

class EmergencyPriorityQueue {
private:
    EmergencyCase* data;    // binary max-heap backing array
    int capacity;
    int count;
    long long nextSeq;

    void resize(int newCap);
    static bool moreUrgent(const EmergencyCase& a, const EmergencyCase& b);
    void heapifyUp(int idx);
    void heapifyDown(int idx);

public:
    EmergencyPriorityQueue(int initialCap = 16);
    ~EmergencyPriorityQueue();

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void push(const std::string& name, const std::string& type, int priority);
    EmergencyCase popMax();            // remove most critical
    EmergencyCase peekMax() const;     // view most critical (no remove)

    // prints WITHOUT changing the queue (copies to temp and pops from the copy)
    void printAllByPriority(std::ostream& os) const;

    void clear();
};

#endif
