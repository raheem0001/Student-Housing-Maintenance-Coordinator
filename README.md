# Student Housing Maintenance Coordinator

A CS212 Data Structures project for managing student housing rooms and maintenance requests.

## Project Overview

The program is a console application. Students can submit and manage maintenance requests. An admin can manage rooms, process requests, undo the last repair, and check system status.

The program keeps its data in memory while it runs. Data is lost when the program closes.

## Main Features

### Admin

- Load sample data once, before adding rooms or requests.
- Add or remove a room.
- Process the next pending request.
- Undo the last completed repair.
- Display all requests.
- Inspect the Queue, Stack, and BST status.

### Student

- Display all rooms.
- Submit a maintenance request.
- Search for a request by ID.
- Update a request description.
- Delete a pending request.
- Rank rooms by their number of open requests.

## Data Structures

- **Queue:** Stores pending request IDs in arrival order. It uses FIFO, so the oldest request is processed first. The Queue uses linked nodes and can grow dynamically.
- **Stack:** Stores completed request IDs. It uses LIFO, so Undo Last Repair restores the latest completed request first. The Stack has a limit of 100 IDs.
- **Room Linked List:** Stores room numbers, building names, and open-request counts.
- **Binary Search Tree:** Stores full maintenance requests, ordered by request ID. Inorder traversal displays requests by ID.

The program connects these structures to keep request records and room counts updated during submission, processing, undo, and deletion.

## Sample Data

Choose **Load Sample Data** from the Admin Menu before adding rooms or requests. It loads 10 rooms and 15 pending requests. Sample data can be loaded only once.

## Build and Run

1. Open the Visual Studio solution (`.sln`) or project (`.vcxproj`) file.
2. Select the **Debug** configuration and **x64** platform.
3. Choose **Build > Build Solution**.
4. Choose **Debug > Start Without Debugging**.
5. Select Admin or Student and follow the menu prompts.

## Project Files

- `Student Housing Maintenance Coordinator.cpp` — program entry point and menus.
- `Coordinator.h` — connects room and request operations.
- `Models.h` — room and maintenance request records.
- `Queue.h` — pending request Queue.
- `Stack.h` — completed request Stack.
- `RoomList.h` — room linked list.
- `BST.h` — request Binary Search Tree.
- `Utils.h` — input helper functions.

## Limitations

- The program does not save data to a file or database.
- The Stack can store up to 100 completed request IDs.
- Request IDs increase in order. This can make the unbalanced BST lean to the right and make some operations slower.
- Choosing Admin or Student displays a menu; it does not verify a user account.
