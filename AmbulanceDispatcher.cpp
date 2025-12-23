#include "AmbulanceDispatcher.hpp"

// Ambulance Constructors
Ambulance::Ambulance()
    : ambulanceID(""), driverName(""), status("Available") {}

Ambulance::Ambulance(string id, string driver)
    : ambulanceID(id), driverName(driver), status("Available") {}

// Circular Queue Implementation
CircularQueue::CircularQueue(int size) {
    capacity = size;
    queue = new Ambulance[capacity];
    front = 0;
    rear = -1;
    count = 0;
}

CircularQueue::~CircularQueue() {
    delete[] queue;
}

bool CircularQueue::isFull() { return count == capacity; }
bool CircularQueue::isEmpty() { return count == 0; }
int CircularQueue::size() { return count; }


// Check if ambulance ID already exists
bool CircularQueue::containsID(const string& id) {
    if (isEmpty()) return false;

    int index = front;
    for (int i = 0; i < count; i++) {
        if (queue[index].ambulanceID == id)
            return true;

        index = (index + 1) % capacity;
    }
    return false;
}


// Add ambulance to circular queue
bool CircularQueue::enqueue(Ambulance amb) {
    if (isFull()) {
        cout << RED << "ERROR: Queue full!" << RESET << endl;
        return false;
    }
    rear = (rear + 1) % capacity;
    queue[rear] = amb;
    count++;
    return true;
}

// Remove ambulance from queue (not used but included)
bool CircularQueue::dequeue(Ambulance& amb) {
    if (isEmpty()) return false;

    amb = queue[front];
    front = (front + 1) % capacity;
    count--;
    return true;
}

// Rotation Logic
bool CircularQueue::rotate() {
    if (isEmpty()) {
        cout << RED << "ERROR: No ambulances to rotate!" << RESET << endl;
        return false;
    }
    if (count == 1) {
        cout << YELLOW << "INFO: Only one ambulance. No rotation needed." << RESET << endl;
        return true;
    }

    cout << "--- ROTATION DUTY DETAIL ---" << endl;

    // Step 1: Convert old RESTING to AVAILABLE
    for (int i = 0; i < count; i++) {
        int idx = (front + i) % capacity;
        if (queue[idx].status == "Resting")
            queue[idx].status = "Available";
    }

    // Step 2: Current ON DUTY
    Ambulance previous = queue[front];
    cout << "Previous On Duty: " << GREEN << previous.ambulanceID << RESET << endl;

    // Step 3: Move front forward
    front = (front + 1) % capacity;

    // Step 4: Set new ON DUTY
    queue[front].status = "On Duty";

    // Step 5: Move old ON DUTY to RESTING and push to rear
    previous.status = "Resting";
    rear = (rear + 1) % capacity;
    queue[rear] = previous;

    cout << "New On Duty: " << GREEN << queue[front].ambulanceID << RESET << endl;
    return true;
}


// Display Function
void CircularQueue::display() {
    system("cls");

    if (isEmpty()) {
        cout << RED << "\n--- EMPTY SCHEDULE ---\n" << RESET;
        return;
    }

    cout << "---------- AMBULANCE SCHEDULE ----------\n";
    cout << "Front Index: " << front << "   Rear Index: " << rear << endl;
    cout << "Total: " << count << "/" << capacity << endl;

    int index = front;
    for (int i = 0; i < count; i++) {

        string marker = (i == 0 ? ">>> " : "    ");
        string color = RESET;

        if (queue[index].status == "On Duty") color = GREEN;
        else if (queue[index].status == "Resting") color = YELLOW;

        cout << marker 
             << color
             << left << setw(10) << queue[index].ambulanceID
             << setw(20) << queue[index].driverName
             << setw(15) << queue[index].status
             << RESET << endl;

        index = (index + 1) % capacity;
    }

}



// Search ambulance by ID inside queue
Ambulance* CircularQueue::searchByID(const string& id) {
    if (isEmpty()) return nullptr;

    int index = front;
    for (int i = 0; i < count; i++) {
        if (queue[index].ambulanceID == id)
            return &queue[index];

        index = (index + 1) % capacity;
    }
    return nullptr;
}

// Dispatcher Functions
AmbulanceDispatcher::AmbulanceDispatcher(int maxAmbulances) {
    schedule = new CircularQueue(maxAmbulances);
}

AmbulanceDispatcher::~AmbulanceDispatcher() {
    delete schedule;
}


// Safe input
string AmbulanceDispatcher::getNonEmptyInput(string label) {
    string input;
    while (true) {
        cout << label;
        getline(cin, input);
        if (!input.empty()) return input;

        cout << RED << "Input cannot be empty.\n" << RESET;
    }
}


// Register new ambulance
void AmbulanceDispatcher::registerAmbulance() {
    system("cls");
    cout << "----- REGISTER NEW AMBULANCE -----\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string id = getNonEmptyInput("Enter Ambulance ID: ");

    // Prevent duplicate IDs
    while (schedule->containsID(id)) {
        cout << RED << "ERROR: Ambulance ID already exists! Try again.\n" << RESET;
        id = getNonEmptyInput("Enter Ambulance ID: ");
    }

    string driver = getNonEmptyInput("Enter Driver Name: ");

    Ambulance amb(id, driver);

    // First ambulance becomes ON DUTY
    if (schedule->isEmpty())
        amb.status = "On Duty";

    schedule->enqueue(amb);

    cout << GREEN << "Ambulance Registered Successfully!\n" << RESET;
}


// Trigger rotation
void AmbulanceDispatcher::rotateAmbulanceShift() {
    system("cls");
    schedule->rotate();
}

// Show schedule
void AmbulanceDispatcher::displayAmbulanceSchedule() {
    system("cls");
    schedule->display();
}


// Search function
void AmbulanceDispatcher::searchAmbulance() {
    system("cls");
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string id = getNonEmptyInput("Enter Ambulance ID to search: ");

    Ambulance* result = schedule->searchByID(id);

    if (!result) {
        cout << RED << "Ambulance not found.\n" << RESET;
        return;
    }

    cout << "\n----- SEARCH RESULT -----\n";
    cout << "Ambulance ID: " << result->ambulanceID << endl;
    cout << "Driver Name : " << result->driverName << endl;
    cout << "Status      : " << result->status << endl;
}


// Menu
void AmbulanceDispatcher::displayMenu() {
    cout << "\n--- AMBULANCE DISPATCHER MENU ---\n";
    cout << " 1. Register Ambulance\n";
    cout << " 2. Rotate Ambulance Shift\n";
    cout << " 3. Display Ambulance Schedule\n";
    cout << " 4. Search Ambulance by ID\n";
    cout << " 5. Exit\n";
    cout << "----------------------------------\n";
    cout << "Enter your choice: ";
}


// Program loop
void AmbulanceDispatcher::run() {
    int choice;

    do {
        displayMenu();

        cin >> choice;

        // ERROR HANDLING for invalid input (e.g., "abc")
        if (cin.fail()) {
            cin.clear();  // reset fail flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input

            cout << RED << "Invalid input! Please enter a number between 1 - 5.\n" << RESET;
            continue; // restart loop
        }

        switch (choice) {
            case 1: registerAmbulance(); break;
            case 2: rotateAmbulanceShift(); break;
            case 3: displayAmbulanceSchedule(); break;
            case 4: searchAmbulance(); break;
            case 5: cout << "Exiting...\n"; break;
            default:
                cout << RED << "Invalid choice! Please enter a number 1 - 5.\n" << RESET;
        }

    } while (choice != 5);
}
