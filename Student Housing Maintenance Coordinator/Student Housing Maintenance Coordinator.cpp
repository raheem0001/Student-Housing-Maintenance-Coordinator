 
#include <iostream>
#include <string>
using namespace std;

struct MaintenanceRecord {
    int requestId;
    int roomNumber;
    string type;
    string description;
    string technician;
    string date;

    MaintenanceRecord() {
        requestId = 0;
        roomNumber = 0;
    }

    MaintenanceRecord(int id, int room, string t, string desc, string tech, string d) {
        requestId = id;
        roomNumber = room;
        type = t;
        description = desc;
        technician = tech;
        date = d;
    }

    void print() const {
        cout << "\nRequest ID: " << requestId;
        cout << "\nRoom: " << roomNumber;
        cout << "\nType: " << type;
        cout << "\nDescription: " << description;
        cout << "\nTechnician: " << technician;
        cout << "\nDate: " << date << "\n";
    }
};

class MaintenanceStack {
private:
    static const int MAX_SIZE = 100;
    MaintenanceRecord items[MAX_SIZE];
    int topIndex;

public:
    // Start with an empty stack
    MaintenanceStack() {
        topIndex = -1;
    }

    // Add a record to the top
    bool push(MaintenanceRecord record) {
        if (topIndex == MAX_SIZE - 1)
            return false;

        items[++topIndex] = record;
        return true;
    }

    // Remove the last added record
    bool pop(MaintenanceRecord& record) {
        if (isEmpty())
            return false;

        record = items[topIndex--];
        return true;
    }

    // Get the last record without removing it
    bool peek(MaintenanceRecord& record) const {
        if (isEmpty())
            return false;

        record = items[topIndex];
        return true;
    }

    // Check if the stack is empty
    bool isEmpty() const {
        return topIndex == -1;
    }

    // Return the number of records
    int size() const {
        return topIndex + 1;
    }

    // Display records from newest to oldest
    void display() const {
        if (isEmpty()) {
            cout << "No completed requests.\n";
            return;
        }

        for (int i = topIndex; i >= 0; i--)
            items[i].print();
    }
};

int main() {
    MaintenanceStack stack;
    MaintenanceRecord record;

    stack.push(MaintenanceRecord(101, 205, "Electrical",
        "Fix lights", "Ahmed", "25/11/2026"));

    stack.push(MaintenanceRecord(102, 310, "Plumbing",
        "Fix water leak", "Mohamed", "26/11/2026"));

    cout << "Completed Requests:\n";
    stack.display();

    cout << "\nTotal: " << stack.size();

    return 0;
}
