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

    while (true) {
        cout << "\nChoose your role\n";
        cout << "1. Admin\n";
        cout << "2. Student\n";
        cout << "0. Exit\n";

        int role = readInt("Enter your choice: ");

        if (role == 0) {
            cout << "Exiting...\n";
            break;
        }

        if (role == 1) {
            while (true) {
                cout << "\nAdmin Menu\n";
                cout << "1. Load Sample Data\n";
                cout << "2. Add Room\n";
                cout << "3. Remove Room\n";
                cout << "4. Process Next Request\n";
                cout << "5. Undo Last Repair\n";
                cout << "6. Display All Requests\n";
                cout << "7. Inspect System Status\n";
                cout << "0. Back to Role Menu\n";

                int choice = readInt("Enter your choice: ");
                int roomNum;
                int reqID;
                string building;
                string issue;

                switch (choice) {
                case 0:
                    break;

                case 1:
                    coordinator.loadSampleData();
                    break;

                case 2:
                    roomNum = readInt("Enter Room Number: ");
                    cout << "Enter Building Name: ";
                    getline(cin >> ws, building);
                    coordinator.addRoom(roomNum, building);
                    break;

                case 3:
                    roomNum = readInt("Enter Room Number to remove: ");
                    coordinator.removeRoom(roomNum);
                    break;

                case 4:
                    coordinator.processNextRequest();
                    break;

                case 5:
                    coordinator.undoLastRepair();
                    break;

                case 6:
                    coordinator.displayAllRequests();
                    break;

                case 7:
                    coordinator.inspectSystemStatus();
                    cout << "\n";
                    break;

                default:
                    cout << "Invalid choice. Please choose from 0 to 7.\n";
                }

                if (choice == 0) {
                    break;
                }

                cout << "\n1. Return to Admin Menu\n";
                cout << "2. Return to Role Menu\n";
                cout << "0. Exit\n";

                int nextAction = readInt("Enter your choice: ");

                if (nextAction == 2) {
                    break;
                }
                if (nextAction == 0) {
                    return 0;
                }
                if (nextAction != 1) {
                    cout << "Invalid choice. Returning to Admin Menu.\n";
                }
            }
        }
        else if (role == 2) {
            while (true) {
                cout << "\nStudent Menu\n";
                cout << "1. Display All Rooms\n";
                cout << "2. Submit Maintenance Request\n";
                cout << "3. Search Request by ID\n";
                cout << "4. Update Request Issue\n";
                cout << "5. Delete Request\n";
                cout << "6. Rank Rooms by Active Problems\n";
                cout << "0. Back to Role Menu\n";

                int choice = readInt("Enter your choice: ");
                int roomNum;
                int reqID;
                string issue;

                switch (choice) {
                case 0:
                    break;

                case 1:
                    coordinator.displayAllRooms();
                    break;

                case 2:
                    roomNum = readInt("Enter Room Number: ");
                    cout << "Enter your problem: ";
                    getline(cin >> ws, issue);
                    coordinator.submitRequest(roomNum, issue);
                    break;

                case 3:
                    reqID = readInt("Enter Request ID: ");
                    coordinator.searchRequest(reqID);
                    break;

                case 4:
                    reqID = readInt("Enter Request ID to update: ");
                    cout << "Enter the new problem description: ";
                    getline(cin >> ws, issue);
                    coordinator.updateRequest(reqID, issue);
                    break;

                case 5:
                    reqID = readInt("Enter Request ID to delete: ");
                    coordinator.deleteRequest(reqID);
                    break;

                case 6:
                    coordinator.rankRoomsByFaults();
                    break;

                default:
                    cout << "Invalid choice. Please choose from 0 to 6.\n";
                }

                if (choice == 0) {
                    break;
                }

                cout << "\n1. Return to Student Menu\n";
                cout << "2. Return to Role Menu\n";
                cout << "0. Exit\n";

                int nextAction = readInt("Enter your choice: ");

                if (nextAction == 2) {
                    break;
                }
                if (nextAction == 0) {
                    return 0;
                }
                if (nextAction != 1) {
                    cout << "Invalid choice. Returning to Student Menu.\n";
                }

            }
        }
        else {
            cout << "Invalid role. Please choose 0, 1, or 2.\n";
        }
    }

    return 0;
}

//int main() {
//    MaintenanceCoordinator coordinator;
//    int choice;
//    while (true) {
//        cout << "   Maintenance Coordinator Menu\n\n";
//        cout << "Choose from the menu\n";
//        cout << "1. Add Room\n";
//        cout << "2. Remove Room\n";
//        cout << "3. Display All Rooms\n";
//        cout << "4. Submit Maintenance Request\n";
//        cout << "5. Process Next Request\n";
//        cout << "6. Undo Last Repair\n";
//        cout << "7. Search Request by ID\n";
//        cout << "8. Update Request Issue\n";
//        cout << "9. Delete Request\n";
//        cout << "10. Display All Requests\n";
//        cout << "11. Rank Rooms by Active Problems\n";
//        cout << "12. Inspect System Status\n";
//        cout << "0. Exit\n";
//        cout << "ENTER YOUR CHOICE.\n";
//        if (!(cin >> choice)) {
//            cin.clear();
//            clearInput();
//            cout << "Invalid Input Please Enter a Number From 0 to 12.\n";
//            continue;
//        }
//        if (choice == 0) {
//            cout << "Exiting....\n ";
//            break;
//        }
//        int roomNum, reqID;
//        string building, issue;
//        switch (choice) {
//        case 1:
//            roomNum = readInt("Enter Room Number: ");
//            cout << "Enter Bulding Name: ";
//            getline(cin >> ws, building);
//            coordinator.addRoom(roomNum, building);
//            break;
//            
//        case 2:
//            roomNum = readInt("Enter Room Number to remove: ");
//            coordinator.removeRoom(roomNum);
//            break;
//
//        case 3:
//            coordinator.displayAllRooms();
//            break;
//            
//        case 4:
//            roomNum = readInt("Enter Room Number: ");
//            cout << "Please enter your problem ";
//            getline(cin >> ws, issue);
//            coordinator.submitRequest(roomNum, issue);
//                break;
//
//        case 5:
//            coordinator.processNextRequest();
//            break;
//
//        case 6: 
//            coordinator.undoLastRepair();
//            break;
//
//        case 7:
//            reqID = readInt("Please Enter Request ID: ");
//            coordinator.searchRequest(reqID);
//            break;
//
//        case 8:
//            reqID = readInt("Enter the Request ID to update: ");
//            cout << "Enter The New Problem Description: ";
//            getline(cin >> ws, issue);
//            coordinator.updateRequest(reqID, issue);
//            break;
//
//        case 9:
//            reqID = readInt("Enter Request ID to delete: ");
//            coordinator.deleteRequest(reqID);
//            break;
//            
//        case 10:
//            coordinator.displayAllRequests();
//            break;
//
//        case 11:
//            coordinator.rankRoomsByFaults();
//            break;
//
//        case 12:
//            coordinator.inspectSystemStatus();
//            cout << "\n";
//            break;
//            
//        default:
//            cout << "Invalid Choice Please enter a number from 0 to 12.\n";
//            continue;
//        }
//        int nextAction;
//        while (true) {
//            cout << "1. Return to main menu\n";
//            cout << "0. Exit\n";
//        
//        if (cin >> nextAction && (nextAction == 1 || nextAction == 0)) {
//            break;
//        }
//        cin.clear();
//        clearInput();
//        cout << "Invalid input please enter 1 or 0 \n";
//
//    }
//    if (nextAction == 0) {
//        cout << "Exiting....\n";
//        break;
//    }
//}
//return 0;
//}
