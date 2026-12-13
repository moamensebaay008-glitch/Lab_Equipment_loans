Lab Equipment Management System

1. Project Description

The Lab Equipment Management System is a console-based C++ application designed to manage laboratory equipment and student borrowing operations.

The system allows users to add, update, delete, search, and display equipment records. It also manages student borrowing records, waiting requests, and operation history using different data structures.

2. Technologies Used

- Programming Language: C++
- IDE: Microsoft Visual Studio
- Application Type: Console Application

3. Data Structures Used

The project uses the following data structures:

- Linked List: Stores equipment records and active borrowing records.
- Stack: Maintains the history of system operations.
- Circular Queue: Manages student waiting requests using FIFO.
- Binary Search Tree (BST): Stores equipment IDs and supports searching, insertion, deletion, and traversal.

4. Project Setup and Installation

To open and run the project using Microsoft Visual Studio:

1. Install Microsoft Visual Studio with the Desktop development with C++ workload.
2. Open Microsoft Visual Studio.
3. Select Create a new project.
4. Choose Empty Project (C++).
5. Enter the project name: "LabEquipmentSystem".
6. Open Solution Explorer.
7. Right-click Source Files.
8. Select Add → New Item.
9. Choose C++ File (.cpp) and name it "main.cpp".
10. Paste the project source code into the file.
11. Save the project.

5. Building and Running the Project

1. Open the project in Microsoft Visual Studio.
2. Select Build → Build Solution or press "Ctrl + Shift + B".
3. Make sure the project builds successfully without errors.
4. Select Debug → Start Without Debugging or press "Ctrl + F5".
5. The console window will appear and display the main menu.

6. Main Menu Options

The application provides the following operations:

Option| Operation
1| Add Equipment
2| Delete Equipment
3| Update Equipment
4| Display Equipment
5| Linear Search
6| BST Search
7| Borrow Equipment
8| Return Equipment
9| Display Stack History
10| Pop History
11| Peek History
12| Display Waiting Queue
13| Inorder Traversal
14| Preorder Traversal
15| Count Equipment
16| Stack Size
17| Queue Size
18| Display Active Loans
0| Exit

7. Basic Usage

1. Run the application.
2. Select an operation by entering its corresponding menu number.
3. Enter the required information when prompted.
4. Follow the instructions displayed by the program.
5. Select "0" to exit the application.

8. Important Notes

- Equipment records and active borrowing records are stored using dynamically allocated Linked Lists.
- The Stack has a maximum capacity of 100 operation records.
- The Circular Queue has a maximum capacity of 100 waiting requests.
- Waiting requests are processed using the FIFO principle.
- The Stack history records operations, but removing a history entry does not undo the original operation.
- All application data is stored in memory and is lost when the program terminates.

9. Project Execution

The project is designed to run as a C++ Console Application through Microsoft Visual Studio.

Make sure the C++ development workload is installed and the project is configured correctly before building and running the application.