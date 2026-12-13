#include <iostream>
#include <string>
#include <sstream>
using namespace std;
struct Equipment {
    int id;
    string name;
    int quantity;
    int available;
    int borrowed;
    Equipment* next;
};

Equipment* head = NULL;

const int MAX_STACK = 100;

string history[MAX_STACK];
int top = -1;

bool isEmptyStack() {
    return top == -1;
}

int stackSize() {
    return top + 1;
}

bool push(string action) {
    if (top == MAX_STACK - 1) {
        cout << "History is full! Action was not recorded.\n";
        return false;
    }

    top++;
    history[top] = action;
    return true;
}

void pop() {
    if (isEmptyStack()) {
        cout << "History is empty!\n";
        return;
    }

    cout << "Removed: " << history[top] << endl;
    top--;
}

void peek() {
    if (isEmptyStack()) {
        cout << "History is empty!\n";
        return;
    }

    cout << "Last Action: " << history[top] << endl;
}

void displayHistory() {
    if (isEmptyStack()) {
        cout << "History is empty!\n";
        return;
    }

    for (int i = top; i >= 0; i--) {
        cout << history[i] << endl;
    }
}

const int MAX_QUEUE = 100;
struct Request {
    int studentID;
    string studentName;
    int equipmentID;
    int quantity;
};

Request requests[MAX_QUEUE];

int front = 0;
int rear = -1;
int queueCount = 0;

bool isEmptyQueue() {
    return queueCount == 0;
}

int queueSize() {
    return queueCount;
}

bool enqueue(Request newRequest) {
    if (queueCount == MAX_QUEUE) {
        cout << "Waiting Queue is full!\n";
        return false;
    }

    rear = (rear + 1) % MAX_QUEUE;
    requests[rear] = newRequest;
    queueCount++;

    return true;
}

bool dequeue(Request& removedRequest) {
    if (isEmptyQueue()) {
        return false;
    }

    removedRequest = requests[front];

    front = (front + 1) % MAX_QUEUE;
    queueCount--;

    return true;
}

bool frontRequest(Request& firstRequest) {
    if (isEmptyQueue()) {
        return false;
    }

    firstRequest = requests[front];
    return true;
}

void displayQueue() {
    if (isEmptyQueue()) {
        cout << "Waiting Queue is empty!\n";
        return;
    }

    for (int i = 0; i < queueCount; i++) {
        int index = (front + i) % MAX_QUEUE;

        cout << "\nStudent ID: "
            << requests[index].studentID;

        cout << "\nStudent Name: "
            << requests[index].studentName;

        cout << "\nEquipment ID: "
            << requests[index].equipmentID;

        cout << "\nRequested Quantity: "
            << requests[index].quantity;

        cout << "\n-------------------\n";
    }
}

bool hasWaitingRequest(int id) {
    for (int i = 0; i < queueCount; i++) {
        int index = (front + i) % MAX_QUEUE;

        if (requests[index].equipmentID == id) {
            return true;
        }
    }

    return false;
}

bool hasRequestGreaterThan(int id, int quantity) {
    for (int i = 0; i < queueCount; i++) {
        int index = (front + i) % MAX_QUEUE;

        if (requests[index].equipmentID == id &&
            requests[index].quantity > quantity) {
            return true;
        }
    }

    return false;
}
struct TreeNode {
    int id;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* root = NULL;

TreeNode* insertBST(TreeNode* node, int id) {
    if (node == NULL) {
        TreeNode* newNode = new TreeNode;

        newNode->id = id;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (id < node->id) {
        node->left = insertBST(node->left, id);
    }
    else if (id > node->id) {
        node->right = insertBST(node->right, id);
    }

    return node;
}

bool searchBST(TreeNode* node, int id) {
    if (node == NULL) {
        return false;
    }

    if (node->id == id) {
        return true;
    }

    if (id < node->id) {
        return searchBST(node->left, id);
    }

    return searchBST(node->right, id);
}

TreeNode* findMinimum(TreeNode* node) {
    while (node != NULL && node->left != NULL) {
        node = node->left;
    }

    return node;
}

TreeNode* deleteBST(TreeNode* node, int id) {
    if (node == NULL) {
        return NULL;
    }

    if (id < node->id) {
        node->left = deleteBST(node->left, id);
    }
    else if (id > node->id) {
        node->right = deleteBST(node->right, id);
    }
    else {
        if (node->left == NULL && node->right == NULL) {
            delete node;
            return NULL;
        }

        if (node->left == NULL) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == NULL) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* temp = findMinimum(node->right);

        node->id = temp->id;

        node->right = deleteBST(node->right, temp->id);
    }

    return node;
}

void inorder(TreeNode* node) {
    if (node == NULL) {
        return;
    }

    inorder(node->left);
    cout << node->id << " ";
    inorder(node->right);
}

void preorder(TreeNode* node) {
    if (node == NULL) {
        return;
    }

    cout << node->id << " ";
    preorder(node->left);
    preorder(node->right);
}

struct LoanRecord {
    int studentID;
    string studentName;
    int equipmentID;
    int quantity;
    LoanRecord* next;
};

LoanRecord* loanHead = NULL;

LoanRecord* findLoan(int studentID, int equipmentID) {
    LoanRecord* current = loanHead;

    while (current != NULL) {
        if (current->studentID == studentID &&
            current->equipmentID == equipmentID) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

bool addLoanRecord(int studentID, string studentName,
    int equipmentID, int quantity) {

    LoanRecord* current = findLoan(studentID, equipmentID);

    if (current != NULL) {
        current->quantity += quantity;
        current->studentName = studentName;
        return true;
    }

    LoanRecord* newNode = new LoanRecord;

    newNode->studentID = studentID;
    newNode->studentName = studentName;
    newNode->equipmentID = equipmentID;
    newNode->quantity = quantity;
    newNode->next = loanHead;

    loanHead = newNode;

    return true;
}

bool removeLoanQuantity(int studentID, int equipmentID,
    int quantity) {

    LoanRecord* current = loanHead;
    LoanRecord* previous = NULL;

    while (current != NULL) {
        if (current->studentID == studentID &&
            current->equipmentID == equipmentID) {

            if (quantity > current->quantity) {
                return false;
            }

            current->quantity -= quantity;

            if (current->quantity == 0) {
                if (previous == NULL) {
                    loanHead = current->next;
                }
                else {
                    previous->next = current->next;
                }

                delete current;
            }

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

void displayStudentLoans() {
    if (loanHead == NULL) {
        cout << "No active loans!\n";
        return;
    }

    LoanRecord* current = loanHead;

    while (current != NULL) {
        cout << "\nStudent ID: " << current->studentID;
        cout << "\nStudent Name: " << current->studentName;
        cout << "\nEquipment ID: " << current->equipmentID;
        cout << "\nBorrowed Quantity: " << current->quantity;
        cout << "\n-------------------\n";

        current = current->next;
    }
}
int readInt(string message) {
    int value;
    string line;

    while (true) {
        cout << message;

        getline(cin, line);

        stringstream input(line);

        if (input >> value) {
            input >> ws;

            if (input.eof()) {
                return value;
            }
        }

        cout << "Invalid input! Enter a valid integer.\n";
    }
}
string readName(string message) {
    string name;

    cout << message;
    getline(cin >> ws, name);

    return name;
}

Equipment* searchEquipment(int id) {
    Equipment* current = head;

    while (current != NULL) {
        if (current->id == id) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

void addEquipment() {
    int id = readInt("Enter Equipment ID: ");

    if (id <= 0 || searchEquipment(id) != NULL) {
        cout << "Invalid or duplicate ID!\n";
        return;
    }

    string name = readName("Enter Equipment Name: ");

    int quantity = readInt("Enter Total Quantity: ");

    if (name.empty() || quantity <= 0) {
        cout << "Invalid equipment data!\n";
        return;
    }

    Equipment* newNode = new Equipment;

    newNode->id = id;
    newNode->name = name;
    newNode->quantity = quantity;
    newNode->available = quantity;
    newNode->borrowed = 0;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    }
    else {
        Equipment* current = head;

        while (current->next != NULL) {
            current = current->next;
        }

        current->next = newNode;
    }

    root = insertBST(root, id);

    push("Added Equipment: " + name);

    cout << "Equipment added successfully!\n";
}

void displayEquipment() {
    if (head == NULL) {
        cout << "No equipment found!\n";
        return;
    }

    Equipment* current = head;

    while (current != NULL) {
        cout << "\nID: " << current->id;
        cout << "\nName: " << current->name;
        cout << "\nTotal: " << current->quantity;
        cout << "\nAvailable: " << current->available;
        cout << "\nBorrowed: " << current->borrowed;
        cout << "\n-------------------\n";

        current = current->next;
    }
}

void updateEquipment() {
    int id = readInt("Enter Equipment ID: ");

    Equipment* current = searchEquipment(id);

    if (current == NULL) {
        cout << "Equipment not found!\n";
        return;
    }

    string newName = readName("Enter New Name: ");

    int newQuantity = readInt("Enter New Total Quantity: ");

    if (newName.empty() || newQuantity <= 0 ||
        newQuantity < current->borrowed) {

        cout << "Invalid data! Quantity cannot be less than borrowed items.\n";
        return;
    }

    if (hasRequestGreaterThan(id, newQuantity)) {
        cout << "Cannot update! A waiting request exceeds the new quantity.\n";
        return;
    }

    current->name = newName;
    current->quantity = newQuantity;
    current->available = newQuantity - current->borrowed;

    push("Updated Equipment: " + current->name);

    cout << "Equipment updated successfully!\n";
}

void deleteEquipment() {
    int id = readInt("Enter Equipment ID: ");

    Equipment* current = head;
    Equipment* previous = NULL;

    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        cout << "Equipment not found!\n";
        return;
    }

    if (current->borrowed > 0 || hasWaitingRequest(id)) {
        cout << "Cannot delete! Active loans or waiting requests exist.\n";
        return;
    }

    if (previous == NULL) {
        head = current->next;
    }
    else {
        previous->next = current->next;
    }

    delete current;

    root = deleteBST(root, id);

    push("Deleted Equipment ID: " + to_string(id));

    cout << "Equipment deleted successfully!\n";
}

int countEquipment() {
    int count = 0;

    Equipment* current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}

void serveWaitingRequest() {
    Request first;

    while (frontRequest(first)) {
        Equipment* item = searchEquipment(first.equipmentID);

        if (item == NULL) {
            Request removed;
            dequeue(removed);

            cout << "Invalid waiting request removed!\n";
            continue;
        }

        if (item->available < first.quantity) {
            break;
        }

        if (!addLoanRecord(first.studentID, first.studentName,
            first.equipmentID, first.quantity)) {
            break;
        }

        Request served;
        dequeue(served);

        item->available -= served.quantity;
        item->borrowed += served.quantity;

        push("Assigned " + to_string(served.quantity) +
            " units to " + served.studentName);

        cout << served.quantity << " units of "
            << item->name << " assigned to "
            << served.studentName << endl;
    }
}

void borrowEquipment() {
    int studentID = readInt("Enter Student ID: ");

    if (studentID <= 0) {
        cout << "Invalid Student ID!\n";
        return;
    }

    string studentName = readName("Enter Student Name: ");

    if (studentName.empty()) {
        cout << "Invalid Student Name!\n";
        return;
    }

    int numberOfTypes = readInt("How many equipment types? ");

    if (numberOfTypes <= 0) {
        cout << "Invalid number!\n";
        return;
    }

    for (int i = 0; i < numberOfTypes; i++) {
        cout << "\nEquipment " << i + 1 << endl;

        int equipmentID = readInt("Enter Equipment ID: ");
        int quantity = readInt("Enter Requested Quantity: ");

        if (quantity <= 0) {
            cout << "Invalid quantity!\n";
            continue;
        }

        if (!searchBST(root, equipmentID)) {
            cout << "Equipment not found!\n";
            continue;
        }

        Equipment* item = searchEquipment(equipmentID);

        if (quantity > item->quantity) {
            cout << "Requested quantity exceeds total quantity!\n";
            continue;
        }

        if (isEmptyQueue() && item->available >= quantity) {

            if (!addLoanRecord(studentID, studentName,
                equipmentID, quantity)) {
                cout << "Could not register the loan!\n";
                continue;
            }

            item->available -= quantity;
            item->borrowed += quantity;

            push("Borrowed " + to_string(quantity) +
                " of " + item->name);

            cout << "Borrowed successfully!\n";
        }
        else {
            Request newRequest;

            newRequest.studentID = studentID;
            newRequest.studentName = studentName;
            newRequest.equipmentID = equipmentID;
            newRequest.quantity = quantity;

            if (enqueue(newRequest)) {
                push("Waiting request: " + studentName);

                cout << "Added to waiting queue!\n";
            }
        }
    }
}

void returnEquipment() {
    int studentID = readInt("Enter Student ID: ");

    if (studentID <= 0) {
        cout << "Invalid Student ID!\n";
        return;
    }

    int equipmentID = readInt("Enter Equipment ID: ");

    Equipment* item = searchEquipment(equipmentID);

    if (item == NULL) {
        cout << "Equipment not found!\n";
        return;
    }

    LoanRecord* loan = findLoan(studentID, equipmentID);

    if (loan == NULL) {
        cout << "This student has not borrowed this equipment!\n";
        return;
    }

    int quantity = readInt("Enter Return Quantity: ");

    if (quantity <= 0 || quantity > loan->quantity) {
        cout << "Invalid return quantity!\n";
        cout << "This student borrowed only "
            << loan->quantity << " units.\n";
        return;
    }

    if (!removeLoanQuantity(studentID, equipmentID, quantity)) {
        cout << "Could not process the return!\n";
        return;
    }

    item->borrowed -= quantity;
    item->available += quantity;

    push("Returned " + to_string(quantity) +
        " of " + item->name);

    cout << "Returned successfully!\n";

    serveWaitingRequest();
}

void clearEquipmentList() {
    while (head != NULL) {
        Equipment* temp = head;
        head = head->next;
        delete temp;
    }
}

void clearBST(TreeNode* node) {
    if (node == NULL) {
        return;
    }

    clearBST(node->left);
    clearBST(node->right);

    delete node;
}

void clearLoanRecords() {
    while (loanHead != NULL) {
        LoanRecord* temp = loanHead;
        loanHead = loanHead->next;
        delete temp;
    }
}

int main() {
    int choice;

    do {
        cout << "\n========== LAB EQUIPMENT SYSTEM ==========\n";
        cout << "1. Add Equipment\n";
        cout << "2. Delete Equipment\n";
        cout << "3. Update Equipment\n";
        cout << "4. Display Equipment\n";
        cout << "5. Linear Search\n";
        cout << "6. BST Search\n";
        cout << "7. Borrow Equipment\n";
        cout << "8. Return Equipment\n";
        cout << "9. Display Stack History\n";
        cout << "10. Pop History\n";
        cout << "11. Peek History\n";
        cout << "12. Display Waiting Queue\n";
        cout << "13. Inorder Traversal\n";
        cout << "14. Preorder Traversal\n";
        cout << "15. Count Equipment\n";
        cout << "16. Stack Size\n";
        cout << "17. Queue Size\n";
        cout << "18. Display Active Loans\n";
        cout << "0. Exit\n";
        choice = readInt("Choose: ");
        switch (choice) {
        case 1:
            addEquipment();
            break;
        case 2:
            deleteEquipment();
            break;
        case 3:
            updateEquipment();
            break;
        case 4:
            displayEquipment();
            break;

        case 5: {
            int id = readInt("Enter Equipment ID: ");

            Equipment* result = searchEquipment(id);

            if (result != NULL) {
                cout << "Found: " << result->name << endl;
            }
            else {
                cout << "Equipment not found!\n";
            }

            break;
        }

        case 6: {
            int id = readInt("Enter Equipment ID: ");

            if (searchBST(root, id)) {
                cout << "Equipment ID found!\n";
            }
            else {
                cout << "Equipment ID not found!\n";
            }

            break;
        }

        case 7:
            borrowEquipment();
            break;

        case 8:
            returnEquipment();
            break;

        case 9:
            displayHistory();
            break;

        case 10:
            pop();
            break;

        case 11:
            peek();
            break;

        case 12:
            displayQueue();
            break;

        case 13:
            if (root == NULL) {
                cout << "BST is empty!\n";
            }
            else {
                inorder(root);
                cout << endl;
            }
            break;

        case 14:
            if (root == NULL) {
                cout << "BST is empty!\n";
            }
            else {
                preorder(root);
                cout << endl;
            }
            break;

        case 15:
            cout << "Total Equipment Types: "
                << countEquipment() << endl;
            break;

        case 16:
            cout << "Stack Size: " << stackSize() << endl;
            break;

        case 17:
            cout << "Queue Size: " << queueSize() << endl;
            break;

        case 18:
            displayStudentLoans();
            break;

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);
    clearEquipmentList();
    clearBST(root);
    root = NULL;
    clearLoanRecords();
    return 0;
}