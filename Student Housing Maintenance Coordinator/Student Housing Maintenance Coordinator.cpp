 
#include <iostream>
#include <string>
using namespace std;

struct DormRoom {
    int roomNumber; //room number
    string building; //bulding name
    int openRequests; //number of active (uncompleted) maintenance requests for the room
};

struct MaintenanceRequest {
    int requestID; //unique key for BST lookup/sorting and queue/stack tracking 
    int roomNumber; //link the request back to DormRoom in the linked list
    string issueDescription; //the problem
    string status; //completed or Pending 
};
class Stack {
private:      
    int stack[100];
    int n = 100;
    int top = -1;
public:
    // check if the stack is empty
    bool isEmpty() {
        return top == -1;
    }
    // check if the stack is full
    bool isFull() {
        return top == n - 1;
    }
    // return the size of the stack
    int size() {
        return top + 1;
    }
    // push an element to the stack
    void push(int value) {
        if (isFull()) {
            cout << "Stack Overflow\n";
        }
        else {
            top++;
            stack[top] = value;
            cout << value << " pushed to stack\n";
        }
    }
    // remove an element from the stack
    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow\n";
        }
        else {
            cout << stack[top] << " popped from stack\n";
            top--;
        }
    }
    // return the top element of the stack
    int topVal() {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return -1;
        }

        return stack[top];
    }

    // display the elements of the stack
    void display() {
        if (isEmpty()) {
            cout << "Stack is empty\n";
        }
        else {
            cout << "Stack elements (top to bottom):\n";

            for (int i = top; i >= 0; i--) {
                cout << stack[i] << endl;
            }
        }
    };
};
int main() {
    return 0;
}
 
