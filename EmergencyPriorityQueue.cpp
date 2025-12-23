#include "EmergencyPriorityQueue.hpp"
#include <stdexcept>
#include <iomanip>   // for setw, left

EmergencyPriorityQueue::EmergencyPriorityQueue(int initialCap)
    : capacity(initialCap), count(0), nextSeq(0) {
    if (capacity < 2) capacity = 2;
    data = new EmergencyCase[capacity];
}

EmergencyPriorityQueue::~EmergencyPriorityQueue() {
    delete[] data;
}

void EmergencyPriorityQueue::resize(int newCap) {
    if (newCap <= capacity) return;
    EmergencyCase* nd = new EmergencyCase[newCap];
    for (int i = 0; i < count; ++i) nd[i] = data[i];
    delete[] data;
    data = nd;
    capacity = newCap;
}

bool EmergencyPriorityQueue::moreUrgent(const EmergencyCase& a, const EmergencyCase& b) {
    if (a.priority != b.priority) return a.priority > b.priority;  // higher priority first
    return a.arrivalSeq < b.arrivalSeq;                            // earlier arrival first
}

void EmergencyPriorityQueue::heapifyUp(int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (!moreUrgent(data[idx], data[parent])) break;
        EmergencyCase tmp = data[parent];
        data[parent] = data[idx];
        data[idx] = tmp;
        idx = parent;
    }
}

void EmergencyPriorityQueue::heapifyDown(int idx) {
    while (true) {
        int left = idx * 2 + 1;
        int right = left + 1;
        int best = idx;
        if (left < count && moreUrgent(data[left], data[best])) best = left;
        if (right < count && moreUrgent(data[right], data[best])) best = right;
        if (best == idx) break;
        EmergencyCase tmp = data[idx];
        data[idx] = data[best];
        data[best] = tmp;
        idx = best;
    }
}

void EmergencyPriorityQueue::push(const std::string& name, const std::string& type, int priority) {
    if (count == capacity) resize(capacity * 2);
    EmergencyCase ec;
    ec.id = count + 1;       // simple running id for display
    ec.name = name;
    ec.type = type;
    ec.priority = priority;
    ec.arrivalSeq = nextSeq++;
    data[count] = ec;
    heapifyUp(count);
    ++count;
}

EmergencyCase EmergencyPriorityQueue::popMax() {
    if (isEmpty()) throw std::runtime_error("No emergency cases.");
    EmergencyCase top = data[0];
    data[0] = data[count - 1];
    --count;
    heapifyDown(0);
    return top;
}

EmergencyCase EmergencyPriorityQueue::peekMax() const {
    if (isEmpty()) throw std::runtime_error("No emergency cases.");
    return data[0];
}

void EmergencyPriorityQueue::printAllByPriority(std::ostream& os) const {
    if (isEmpty()) { os << "[No pending emergency cases]\n"; return; }

    // Make a temporary copy of the heap and pop in order, leaving *this unchanged*
    int n = count;
    EmergencyCase* temp = new EmergencyCase[n];
    for (int i = 0; i < n; ++i) temp[i] = data[i];

    auto moreUrgentLocal = [](const EmergencyCase& a, const EmergencyCase& b) {
        if (a.priority != b.priority) return a.priority > b.priority;
        return a.arrivalSeq < b.arrivalSeq;
    };

    auto heapifyDownLocal = [&](int idx, int size) {
        while (true) {
            int left = idx * 2 + 1;
            int right = left + 1;
            int best = idx;
            if (left < size && moreUrgentLocal(temp[left], temp[best])) best = left;
            if (right < size && moreUrgentLocal(temp[right], temp[best])) best = right;
            if (best == idx) break;
            EmergencyCase t = temp[idx];
            temp[idx] = temp[best];
            temp[best] = t;
            idx = best;
        }
    };

    // Column widths
    const int W_PRI  = 8;
    const int W_NAME = 18;
    const int W_TYPE = 24;

    // Header
    os << std::left
       << std::setw(W_PRI)  << "Priority" << " | "
       << std::setw(W_NAME) << "Name"     << " | "
       << std::setw(W_TYPE) << "Type"     << "\n";

    os << std::string(W_PRI,  '-')  << " | "
       << std::string(W_NAME, '-')  << " | "
       << std::string(W_TYPE, '-')  << "\n";

    // Pop from temp-heap to print in strict priority order
    int size = n;
    while (size > 0) {
        EmergencyCase top = temp[0];

        os << std::left
           << std::setw(W_PRI)  << top.priority << " | "
           << std::setw(W_NAME) << top.name     << " | "
           << std::setw(W_TYPE) << top.type     << "\n";

        temp[0] = temp[size - 1];
        --size;
        heapifyDownLocal(0, size);
    }

    delete[] temp;
}

void EmergencyPriorityQueue::clear() {
    count = 0;
    nextSeq = 0;
}
