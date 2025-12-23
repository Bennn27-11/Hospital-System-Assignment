#include "MedicalSupplyManager.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class Node {
public:
    int quantity;
    string type;
    string batchno;
    Node * next;
};

class Stack
{
public: 
    Node* top = nullptr;

public:

    bool isEmpty() const { return (top == nullptr) ? true : false; }

    Stack(){
        top = nullptr;
    }

    ~Stack(){
        while(top != nullptr){
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }

    Node peek() const{
        if (isEmpty()) {
            cout << "Stack is empty. Cannot peek." << endl;
        }
        else{} return *top;
    }

    void push(int quantity, string type, string batchno){

        Node * NewNode = new Node();
        NewNode->batchno = batchno;
        NewNode->type = type;
        NewNode->quantity = quantity;
        NewNode->next = top;

        top = NewNode;
    }

    void pop(){
        Node *tobeDeleted = top;
        if(isEmpty()){
            cout << "Stack Is Empty" << endl;
        }
        else{
            top = top->next;
            cout << "Popping The Latest Supply " << tobeDeleted->batchno << endl;
            delete tobeDeleted;
        }
    }

    void show(){
        Node*node;
        if(!isEmpty()){
            node = top;
            while( node != nullptr){
                cout << node->type <<"," << node->quantity <<","<< node->batchno <<endl;
                node = node->next;
            }
            cout << endl;
        }
        else {}cout << "Stack Empty" << endl;
    }

};

string trim(const string& str) {
    if (str.empty()) return "";
    size_t start = 0;
    size_t end = str.size();

    while (start < end && isspace(static_cast<unsigned char>(str[start]))) start++;
    while (end > start && isspace(static_cast<unsigned char>(str[end - 1]))) end--;

    return (start >= end) ? "" : str.substr(start, end - start);
}

bool validateInput(int quantity) {
    if (quantity <= 0) {
        cout << "Invalid quantity. Must be greater than 0." << endl;
        return false;
    }
    return true;
}

bool readFille(const string&filename, Stack &stack){
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open " << filename << endl;
        return false;
    }
    
    string line;

    char delimiter = '|';
    while(getline(file, line)){
        stringstream ss(line);
        string quantityStr, typeStr, batchnoStr;
        getline(ss, typeStr, delimiter);
        getline(ss, quantityStr, delimiter);
        getline(ss, batchnoStr, delimiter);

        int quantity = stoi(trim(quantityStr));
        string type = trim(typeStr);
        string batchno = trim(batchnoStr);

        if (validateInput(quantity)) {
            stack.push(quantity, type, batchno);
        } else {

            continue;
        }

        ss.clear();

        stack.push(quantity, type, batchno);
    }
    file.close();
    return true;
}

void medicalSupplyManagerMenu(){
    Stack stack;

    string filename = "Supply.txt";
    if (readFille(filename, stack)) {
        cout << "File read successfully." << endl;
    } else {
        cout << "Failed to read from file." << endl;
    }


    cout << "=================================" << endl;
    cout << "MEDICAL SUPPLY MANAGER" << endl;
    cout << "=================================" << endl;

    cout << "1. Add Supply Stock:" << endl;
    cout << "2. Use 'Last Added' Supply" << endl;
    cout << "3. View Current Supply Stock" << endl;
    cout << "4. Back to Main Menu" << endl;
    int choice;
    do {
        cout << "Enter Your Choice (1-4): ";
        cin >> choice;
        switch (choice) {
            case 1: {
                int quantity;
                string type , batchno;
                cout << "Enter Supply Type: ";
                cin >> type;
                cout << "Enter Quantity: ";
                cin >> quantity;
                cout << "Enter Batch Number: ";
                cin >> batchno;
                if (validateInput(quantity)) {
                    stack.push(quantity, type, batchno);
                }
                break;
            }
            case 2:
                stack.pop();
                break;
            case 3:
                cout << "\n--- Current Supply Stock ---\n";
                stack.show();
                break;
            case 4:
                cout << "Returning to Main Menu..." << endl;
                break;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 4." << endl;
        }
    }
    while (choice != 4);
}