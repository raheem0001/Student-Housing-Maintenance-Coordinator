
#include <iostream>
using namespace std;

//create node
struct node {
    int data;   //stores the requests
    node* next; //points to the next node
};
//queue class manages requests
class queue {
private:
    node* front;
    node* rear;
public:
    //constructor initialize an empty queue
    queue() {
        front = nullptr;
        rear = nullptr;
    }
//adds a new request to the queue 
    void enqueue(int id) {
        node* newnode = new node();  //create a new node 
        newnode->data = id;          //stores the request id in the new node
        newnode->next = nullptr;     

        //check if the queue is empty
        if (rear == nullptr) {
            front = newnode;  //the new node becomes the first node
            rear = newnode;   //the new node also becomes the last node
        }
        else {

            rear->next = newnode;  //connects to the new node
            rear = newnode;        //updates rear to point to the new last node
        }
        cout << "request added succesfuly !" << endl;
    }
    // remove the first request in the queue 

    void dequeue() {

        //check if the queue is empty
        if (front == nullptr) {
            cout << "queue is empty" << endl;
            return;
        }

        node* temp = front; //saves the address of the first node
        cout << "removed request" << front->data << endl;
        front = front->next;  //moves front to the next data

        //check if the queue became empty
        if (front == nullptr) {

            rear = nullptr; //resets rear because no nodes remain
        }
        delete temp;   // removed the node from the memory
    }

// displays the first request

void showrequest() {

    if (front == nullptr) {         // Checks if the queue is empty
        cout << "Queue is empty!" << endl; 
    }
    else {
        cout << "First Request: " << front->data << endl; // Displays the first request ID
    }
}

// checks if the queue contains no requests
bool isEmpty() {
    return front == nullptr; // Returns true if the queue is empty
}
// display all requests in the queue
void display() {

    if (front == nullptr) { // Checks if the queue is empty

        cout << "Queue is empty!" << endl; // Displays an empty message

        return; // Stops the function

    }

    node* temp = front; 
    // Continue until the end of the queue
    while (temp != nullptr) {
        cout << temp->data <<endl; // Prints the current request ID
        temp = temp->next; // Moves to the next node
    }
}

};

int main()
{
}