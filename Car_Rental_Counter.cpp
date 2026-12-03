#include <iostream>
#include <string>

using namespace std;

struct Car {
    string plate;
    string model;
    string type;
    bool rented;
    string rentedBy;
};

struct RentalRecord {
    string plate;
    string customerName;
    string action;
};

struct RentalRequest {
    string customerName;
    string plate;
};

const int MAX_STACK = 20;
RentalRecord rentalStack[MAX_STACK];
int top = -1;

bool isStackEmpty() {
    return top == -1;
}

bool isStackFull() {
    return top == MAX_STACK - 1;
}

int stackSize() {
    return top + 1;
}

void pushHistory(string plate, string customerName, string action) {
    if (isStackFull()) {
        cout << "[Stack Overflow] Rental history is full!\n";
        return;
    }

    top++;
    rentalStack[top].plate = plate;
    rentalStack[top].customerName = customerName;
    rentalStack[top].action = action;
}

RentalRecord popHistory() {
    RentalRecord emptyRecord = {"", "", ""};

    if (isStackEmpty()) {
        cout << "[Stack Underflow] No rental history to remove.\n";
        return emptyRecord;
    }

    RentalRecord result = rentalStack[top];
    top--;
    return result;
}

void displayHistory() {
    if (isStackEmpty()) {
        cout << "Rental history stack is empty.\n";
        return;
    }

    cout << "\n--- Rental and Return History ---\n";

    for (int i = top; i >= 0; i--) {
        cout << "Plate: " << rentalStack[i].plate
             << " | Customer: " << rentalStack[i].customerName
             << " | Action: " << rentalStack[i].action << "\n";
    }

    cout << "Total Records: " << stackSize() << "/" << MAX_STACK << "\n";
}

const int MAX_QUEUE = 20;
RentalRequest requestQueue[MAX_QUEUE];
int front = -1;
int rear = -1;

bool isQueueEmpty() {
    return front == -1;
}

bool isQueueFull() {
    return (rear + 1) % MAX_QUEUE == front;
}

int queueSize() {
    if (isQueueEmpty()) {
        return 0;
    }

    if (rear >= front) {
        return rear - front + 1;
    }

    return MAX_QUEUE - front + rear + 1;
}

bool requestExists(string customerName, string plate) {
    if (isQueueEmpty()) {
        return false;
    }

    int i = front;

    while (true) {
        if (requestQueue[i].customerName == customerName &&
            requestQueue[i].plate == plate) {
            return true;
        }

        if (i == rear) {
            break;
        }

        i = (i + 1) % MAX_QUEUE;
    }

    return false;
}

void enqueueRequest(RentalRequest request) {
    if (isQueueFull()) {
        cout << "[Queue Overflow] Waiting request queue is full!\n";
        return;
    }

    if (requestExists(request.customerName, request.plate)) {
        cout << "Error: Duplicate rental request!\n";
        return;
    }

    if (front == -1) {
        front = 0;
        rear = 0;
    } else {
        rear = (rear + 1) % MAX_QUEUE;
    }

    requestQueue[rear] = request;

    cout << "Rental request added to waiting queue.\n";
}

RentalRequest dequeueRequest() {
    RentalRequest emptyRequest = {"", ""};

    if (isQueueEmpty()) {
        cout << "[Queue Underflow] No waiting rental requests.\n";
        return emptyRequest;
    }

    RentalRequest result = requestQueue[front];

    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX_QUEUE;
    }

    return result;
}

void displayRequests() {
    if (isQueueEmpty()) {
        cout << "Waiting rental request queue is empty.\n";
        return;
    }

    cout << "\n--- Waiting Rental Requests ---\n";

    int i = front;

    while (true) {
        cout << "Customer: " << requestQueue[i].customerName
             << " | Requested Plate: " << requestQueue[i].plate << "\n";

        if (i == rear) {
            break;
        }

        i = (i + 1) % MAX_QUEUE;
    }

    cout << "Total Requests: " << queueSize() << "/" << MAX_QUEUE << "\n";
}

struct CarNode {
    Car data;
    CarNode* next;
};

CarNode* head = NULL;

bool isListEmpty() {
    return head == NULL;
}

int listSize() {
    int count = 0;
    CarNode* current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}

void insertAvailableCar(Car car) {
    CarNode* newNode = new CarNode;
    newNode->data = car;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        return;
    }

    CarNode* current = head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = newNode;
}

CarNode* searchAvailableCar(string plate) {
    CarNode* current = head;

    while (current != NULL) {
        if (current->data.plate == plate) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

bool deleteAvailableCar(string plate) {
    if (head == NULL) {
        return false;
    }

    if (head->data.plate == plate) {
        CarNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    CarNode* previous = head;
    CarNode* current = head->next;

    while (current != NULL && current->data.plate != plate) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;
    }

    previous->next = current->next;
    delete current;
    return true;
}

void displayAvailableCars() {
    if (isListEmpty()) {
        cout << "Available cars linked list is empty.\n";
        return;
    }

    cout << "\n--- Available Cars ---\n";

    CarNode* current = head;

    while (current != NULL) {
        cout << "Plate: " << current->data.plate
             << " | Model: " << current->data.model
             << " | Type: " << current->data.type << "\n";

        current = current->next;
    }

    cout << "Total Available Cars: " << listSize() << "\n";
}

struct BSTNode {
    Car data;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* root = NULL;

BSTNode* createBSTNode(Car car) {
    BSTNode* newNode = new BSTNode;
    newNode->data = car;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BSTNode* insertBST(BSTNode* node, Car car, bool& inserted) {
    if (node == NULL) {
        inserted = true;
        return createBSTNode(car);
    }

    if (car.plate < node->data.plate) {
        node->left = insertBST(node->left, car, inserted);
    } else if (car.plate > node->data.plate) {
        node->right = insertBST(node->right, car, inserted);
    } else {
        inserted = false;
    }

    return node;
}

BSTNode* searchBST(BSTNode* node, string plate) {
    if (node == NULL || node->data.plate == plate) {
        return node;
    }

    if (plate < node->data.plate) {
        return searchBST(node->left, plate);
    }

    return searchBST(node->right, plate);
}

void inorderBST(BSTNode* node) {
    if (node == NULL) {
        return;
    }

    inorderBST(node->left);

    cout << "Plate: " << node->data.plate
         << " | Model: " << node->data.model
         << " | Type: " << node->data.type
         << " | Status: " << (node->data.rented ? "Rented" : "Available")
         << "\n";

    inorderBST(node->right);
}

void preorderBST(BSTNode* node) {
    if (node == NULL) {
        return;
    }

    cout << "Plate: " << node->data.plate
         << " | Model: " << node->data.model
         << " | Type: " << node->data.type
         << " | Status: " << (node->data.rented ? "Rented" : "Available")
         << "\n";

    preorderBST(node->left);
    preorderBST(node->right);
}

bool addCar(string plate, string model, string type) {
    Car car = {plate, model, type, false, ""};
    bool inserted = false;

    root = insertBST(root, car, inserted);

    if (!inserted) {
        cout << "Error: Duplicate plate number!\n";
        return false;
    }

    insertAvailableCar(car);
    cout << "Car added successfully.\n";
    return true;
}

bool rentCar(string customerName, string plate) {
    BSTNode* carNode = searchBST(root, plate);

    if (carNode == NULL) {
        cout << "Car not found in BST.\n";
        return false;
    }

    if (carNode->data.rented) {
        RentalRequest request = {customerName, plate};
        enqueueRequest(request);
        return false;
    }

    deleteAvailableCar(plate);
    carNode->data.rented = true;
    carNode->data.rentedBy = customerName;

    pushHistory(plate, customerName, "RENTED");

    cout << "Car rented successfully.\n";
    return true;
}

bool returnCar(string customerName, string plate) {
    BSTNode* carNode = searchBST(root, plate);

    if (carNode == NULL) {
        cout << "Car not found in BST.\n";
        return false;
    }

    if (!carNode->data.rented) {
        cout << "Error: This car is already available.\n";
        return false;
    }

    carNode->data.rented = false;
    carNode->data.rentedBy = "";
    insertAvailableCar(carNode->data);

    pushHistory(plate, customerName, "RETURNED");

    cout << "Car returned successfully.\n";
    return true;
}

void searchCarByPlate(string plate) {
    BSTNode* result = searchBST(root, plate);

    if (result == NULL) {
        cout << "Car not found in BST.\n";
        return;
    }

    cout << "\n[Car Found in BST]\n";
    cout << "Plate  : " << result->data.plate << "\n";
    cout << "Model  : " << result->data.model << "\n";
    cout << "Type   : " << result->data.type << "\n";
    cout << "Status : " << (result->data.rented ? "Rented" : "Available") << "\n";

    if (result->data.rented) {
        cout << "Rented By: " << result->data.rentedBy << "\n";
    }
}

void processNextRequest() {
    if (isQueueEmpty()) {
        cout << "No waiting rental requests to process.\n";
        return;
    }

    RentalRequest request = requestQueue[front];
    BSTNode* carNode = searchBST(root, request.plate);

    if (carNode == NULL) {
        cout << "Requested car does not exist. Request remains in queue.\n";
        return;
    }

    if (carNode->data.rented) {
        cout << "Requested car is still rented. Request remains in queue.\n";
        return;
    }

    dequeueRequest();
    rentCar(request.customerName, request.plate);
    cout << "Waiting request processed successfully.\n";
}

void displayAllCarsInBST() {
    if (root == NULL) {
        cout << "BST is empty! No cars to display.\n";
        return;
    }

    cout << "\n--- BST Inorder Traversal ---\n";
    inorderBST(root);

    cout << "\n--- BST Preorder Traversal ---\n";
    preorderBST(root);
}

void displayMenu() {
    cout << "\n====================================\n";
    cout << "       CAR RENTAL COUNTER\n";
    cout << "====================================\n";
    cout << "1. Add Car\n";
    cout << "2. Rent Car\n";
    cout << "3. Return Car\n";
    cout << "4. Process Next Waiting Request\n";
    cout << "5. Search Car by Plate\n";
    cout << "6. Display Available Cars\n";
    cout << "7. Display Rental History\n";
    cout << "8. Display Waiting Requests\n";
    cout << "9. Display All Cars Using BST\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice;

    do {
        displayMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter numbers only.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            string plate;
            string model;
            string type;

            cout << "Enter plate number: ";
            cin >> plate;
            cin.ignore();

            cout << "Enter car model: ";
            getline(cin, model);

            cout << "Enter car type: ";
            getline(cin, type);

            addCar(plate, model, type);
        } else if (choice == 2) {
            string customerName;
            string plate;

            cout << "Enter customer name: ";
            cin >> customerName;

            cout << "Enter plate number: ";
            cin >> plate;

            rentCar(customerName, plate);
        } else if (choice == 3) {
            string customerName;
            string plate;

            cout << "Enter customer name: ";
            cin >> customerName;

            cout << "Enter plate number: ";
            cin >> plate;

            returnCar(customerName, plate);
        } else if (choice == 4) {
            processNextRequest();
        } else if (choice == 5) {
            string plate;

            cout << "Enter plate number: ";
            cin >> plate;

            searchCarByPlate(plate);
        } else if (choice == 6) {
            displayAvailableCars();
        } else if (choice == 7) {
            displayHistory();
        } else if (choice == 8) {
            displayRequests();
        } else if (choice == 9) {
            displayAllCarsInBST();
        } else if (choice == 0) {
            cout << "Exiting Car Rental Counter. Goodbye!\n";
        } else {
            cout << "Invalid Choice! Please select a valid option from the menu.\n";
        }
    } while (choice != 0);

    return 0;
}
