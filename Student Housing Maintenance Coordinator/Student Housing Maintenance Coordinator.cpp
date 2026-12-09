 
#include <iostream>
#include <string>
#include<vector>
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
// One room in the list
struct Room {
    int number = 0;         // room number
    string studentname;     // student's name
    Room* next = NULL;      // points to the next room
};

// The class that manages the list of rooms
class RoomList {
private:
    Room* head = NULL;      // the first room (NULL means no rooms yet)

public:
    // Add a room to the end of the list
    void addRoom(int num, string studentname) {
        Room* newRoom = new Room;
        newRoom->number = num;
        newRoom->studentname = studentname;
        newRoom->next = NULL;

        // If the list is empty, this room is the first one
        if (head == NULL) {
            head = newRoom;
            return;
        }

        // Otherwise, go to the last room and connect the new one after it
        Room* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newRoom;
    }

    // Print all the rooms
    void showRooms() {
        Room* temp = head;
        while (temp != NULL) {
            printf("Room %d - %s\n", temp->number, temp->studentname.c_str());
            temp = temp->next;
        }
    }

    // Find a room by its number
    // Returns the room if found, or NULL if not
    Room* findRoom(int num) {
        Room* temp = head;
        while (temp != NULL) {
            if (temp->number == num) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    // Delete all rooms and free the memory
    // This runs automatically when the object is destroyed
    ~RoomList() {
        Room* temp = head;
        while (temp != NULL) {
            Room* next = temp->next;   // save the next room first
            delete temp;               // delete the current room
            temp = next;
        }
        head = NULL;
    }
};

// Remove any leftover characters from the input (like letters)
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
void insertionSortRooms(vector<DormRoom>& rooms) { // // Pass by reference to sort the original vector directly
    int n = rooms.size(); // Get the total number of rooms
    for (int i = 1; i < n; i++) {//start from the second room
        DormRoom key = rooms[i]; // Store the current room to place it in the right position
        int j = i - 1; // Index of the previous room to compare backwards
        // Shift rooms with fewer open requests to the right (descending order)
        while (j >= 0 && rooms[j].openRequests < key.openRequests) {
            rooms[j + 1] = rooms[j]; // Move the smaller element one position to the right
            j--; // Move backwards to check the next room 
        }

        rooms[j + 1] = key; // Insert the current room into its correct sorted position
    }
}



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
            cout << temp->data << endl; // Prints the current request ID
            temp = temp->next; // Moves to the next node
        }
    }

};

// node of BST
struct RequestNode {
    MaintenanceRequest data;
    RequestNode* left;
    RequestNode* right;

    RequestNode(MaintenanceRequest request) {
        data = request;
        left = nullptr;
        right = nullptr;
    }
};

// insert a request
RequestNode* insertRequest(RequestNode* root, MaintenanceRequest request) {
    if (root == nullptr) {
        return new RequestNode(request);
    }

    if (request.requestID < root->data.requestID) {
        root->left = insertRequest(root->left, request);
    }
    else if (request.requestID > root->data.requestID) {
        root->right = insertRequest(root->right, request);
    }
    else {
        cout << "Duplicate request ID\n";
    }

    return root;
}

// search for a request
RequestNode* searchRequest(RequestNode* root, int requestID) {
    if (root == nullptr || root->data.requestID == requestID) {
        return root;
    }

    if (requestID < root->data.requestID) {
        return searchRequest(root->left, requestID);
    }

    return searchRequest(root->right, requestID);
}

// inorder traversal
void inorderTraversal(RequestNode* root) {
    if (root == nullptr) {
        return;
    }

    inorderTraversal(root->left);

    cout << root->data.requestID << " "
        << root->data.roomNumber << " "
        << root->data.issueDescription << " "
        << root->data.status << endl;

    inorderTraversal(root->right);
}

// preorder traversal
void preorderTraversal(RequestNode* root) {
    if (root == nullptr) {
        return;
    }

    cout << root->data.requestID << " "
        << root->data.roomNumber << " "
        << root->data.issueDescription << " "
        << root->data.status << endl;

    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

// find the smallest node
RequestNode* findSmallest(RequestNode* root) {
    while (root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// delete a request
RequestNode* deleteRequest(RequestNode* root, int requestID) {
    if (root == nullptr) {
        return root;
    }

    if (requestID < root->data.requestID) {
        root->left = deleteRequest(root->left, requestID);
    }
    else if (requestID > root->data.requestID) {
        root->right = deleteRequest(root->right, requestID);
    }
    else {
        if (root->left == nullptr) {
            RequestNode* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == nullptr) {
            RequestNode* temp = root->left;
            delete root;
            return temp;
        }

        RequestNode* temp = findSmallest(root->right);
        root->data = temp->data;
        root->right = deleteRequest(root->right,
            temp->data.requestID);
    }

    return root;
}

// count nodes
int countRequests(RequestNode* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + countRequests(root->left)
        + countRequests(root->right);
}

// calculate height
int treeHeight(RequestNode* root) {
    if (root == nullptr) {
        return 0;
    }

    int leftHeight = treeHeight(root->left);
    int rightHeight = treeHeight(root->right);

    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    }

    return rightHeight + 1;
}

// delete the whole tree
void deleteTree(RequestNode* root) {
    if (root == nullptr) {
        return;
    }

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}






int main() {
    return 0;
}
 
