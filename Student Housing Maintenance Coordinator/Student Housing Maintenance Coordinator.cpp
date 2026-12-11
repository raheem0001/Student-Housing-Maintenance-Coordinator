#include <iostream>
#include <string>
#include "Models.h"
#include "Stack.h"
#include "RoomList.h"
#include "Queue.h"
#include "BST.h"
#include "Coordinator.h"
#include "Utils.h"
using namespace std;



int main() {
    MaintenanceCoordinator coordinator;
    int choice;
    while (true) {
        cout << "   Maintenance Coordinator Menu\n\n";
        cout << "Choose from the menu\n";
        cout << "1. Add Room\n";
        cout << "2. Remove Room\n";
        cout << "3. Display All Rooms\n";
        cout << "4. Submit Maintenance Request\n";
        cout << "5. Process Next Request\n";
        cout << "6. Undo Last Repair\n";
        cout << "7. Search Request by ID\n";
        cout << "8. Update Request Issue\n";
        cout << "9. Delete Request\n";
        cout << "10. Display All Requests\n";
        cout << "11. Rank Rooms by Active Problems\n";
        cout << "12. Inspect System Status\n";
        cout << "0. Exit\n";
        cout << "ENTER YOUR CHOICE.\n";
        if (!(cin >> choice)) {
            cin.clear();
            clearInput();
            cout << "Invalid Input Please Enter a Number From 0 to 12.\n";
            continue;
        }
        if (choice == 0) {
            cout << "Exiting....\n ";
            break;
        }
        int roomNum, reqID;
        string building, issue;
        switch (choice) {
        case 1:
            roomNum = readInt("Enter Room Number: ");
            cout << "Enter Bulding Name: ";
            getline(cin >> ws, building);
            coordinator.addRoom(roomNum, building);
            break;
            
        case 2:
            roomNum = readInt("Enter Room Number to remove: ");
            coordinator.removeRoom(roomNum);
            break;

        case 3:
            coordinator.displayAllRooms();
            break;
            
        case 4:
            roomNum = readInt("Enter Room Number: ");
            cout << "Please enter your problem ";
            getline(cin >> ws, issue);
            coordinator.submitRequest(roomNum, issue);
                break;

        case 5:
            coordinator.processNextRequest();
            break;

        case 6: 
            coordinator.undoLastRepair();
            break;

        case 7:
            reqID = readInt("Please Enter Request ID: ");
            coordinator.searchRequest(reqID);
            break;

        case 8:
            reqID = readInt("Enter the Request ID to update: ");
            cout << "Enter The New Problem Description: ";
            getline(cin >> ws, issue);
            coordinator.updateRequest(reqID, issue);
            break;

        case 9:
            reqID = readInt("Enter Request ID to delete: ");
            coordinator.deleteRequest(reqID);
            break;
            
        case 10:
            coordinator.displayAllRequests();
            break;

        case 11:
            coordinator.rankRoomsByFaults();
            break;

        case 12:
            coordinator.inspectSystemStatus();
            cout << "\n";
            break;
            
        default:
            cout << "Invalid Choice Please enter a number from 0 to 12.\n";
            continue;
        }
        int nextAction;
        while (true) {
            cout << "1. Return to main menu\n";
            cout << "0. Exit\n";
        
        if (cin >> nextAction && (nextAction == 1 || nextAction == 0)) {
            break;
        }
        cin.clear();
        clearInput();
        cout << "Invalid input please enter 1 or 0 \n";

    }
    if (nextAction == 0) {
        cout << "Exiting....\n";
        break;
    }
}
return 0;
}
