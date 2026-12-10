#include <iostream>
#include <string>
using namespace std;

struct Car {
    string plate;
    string brand;
    string model;
    string type;
    double price;
    bool rented;
    string rentedBy;
    int rentedDays;
};

struct RentalRecord {
    string plate;
    string customerName;
    string action;
    int days;
    double totalCost;
};

struct RentalRequest {
    string customerName;
    string plate;
    int days;
};

const int MAX_CARS = 100;
const int MAX_STACK = 20;
const int MAX_QUEUE = 20;

string readLine(string prompt) {
    string text;
    cout << prompt;
    getline(cin, text);
    return text;
}

string readText(string prompt) {
    string text = readLine(prompt);
    while (cin && text.empty()) {
        cout << "Enter something.\n";
        text = readLine(prompt);
    }
    return text;
}

string readPlate(string prompt) {
    string plate = readText(prompt);
    for (int i = 0; i < (int)plate.size(); i++) {
        if (plate[i] >= 'a' && plate[i] <= 'z') {
            plate[i] = plate[i] - 'a' + 'A';
        }
    }
    return plate;
}

// Clear bad input and check for extra characters after a number.
bool checkNumber() {
    if (cin.fail()) {
        if (!cin.eof()) {
            cin.clear();
            string junk;
            getline(cin, junk);
        }
        return false;
    }
    string rest;
    if (!cin.eof()) {
        getline(cin, rest);
    }
    for (int i = 0; i < (int)rest.size(); i++) {
        if (rest[i] != ' ' && rest[i] != '\t') {
            return false;
        }
    }
    return true;
}

int readInt(string prompt, int low, int high) {
    while (cin) {
        int num = 0;
        cout << prompt;
        cin >> num;
        if (checkNumber() && num >= low && num <= high) {
            return num;
        }
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
    return -1;
}

double readPrice(string prompt) {
    while (cin) {
        double price = 0;
        cout << prompt;
        cin >> price;
        if (checkNumber() && price > 0) {
            return price;
        }
        cout << "Enter a positive price.\n";
    }
    return -1;
}

void printCar(Car c) {
    cout << "Plate: " << c.plate << " | Brand: " << c.brand
        << " | Model: " << c.model << " | Type: " << c.type
        << " | Price: " << c.price;
}

// Stack
RentalRecord history[MAX_STACK];
int historyTop = -1;

bool stackEmpty() {
    return historyTop == -1;
}

bool stackFull() {
    return historyTop == MAX_STACK - 1;
}

void pushHistory(string plate, string customerName, string action, int days, double totalCost) {
    if (stackFull()) {
        cout << "History is full, oldest record removed.\n";
        for (int i = 0; i < historyTop; i++) {
            history[i] = history[i + 1];
        }
        historyTop--;
    }
    RentalRecord r = { plate, customerName, action, days, totalCost };
    historyTop++;
    history[historyTop] = r;
}

void popHistory() {
    if (!stackEmpty()) {
        historyTop--;
    }
}

RentalRecord peekHistory() {
    if (stackEmpty()) {
        return RentalRecord();
    }
    return history[historyTop];
}

void displayHistory() {
    if (stackEmpty()) {
        cout << "History is empty.\n";
        return;
    }
    cout << "\n--- Rental History (newest first) ---\n";
    for (int i = historyTop; i >= 0; i--) {
        RentalRecord r = history[i];
        cout << "Plate: " << r.plate << " | Customer: " << r.customerName
            << " | Action: " << r.action << " | Days: " << r.days
            << " | Total: " << r.totalCost << "\n";
    }
    cout << "Records: " << historyTop + 1 << "/" << MAX_STACK << "\n";
}

// Queue
RentalRequest requests[MAX_QUEUE];
int requestCount = 0;

bool queueEmpty() {
    return requestCount == 0;
}

bool queueFull() {
    return requestCount == MAX_QUEUE;
}

bool requestExists(string customerName, string plate) {
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].customerName == customerName && requests[i].plate == plate) {
            return true;
        }
    }
    return false;
}

int countRequestsForPlate(string plate) {
    int count = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].plate == plate) {
            count++;
        }
    }
    return count;
}

void enqueueRequest(RentalRequest r) {
    if (queueFull()) {
        cout << "Queue overflow: waiting queue is full.\n";
        return;
    }
    if (requestExists(r.customerName, r.plate)) {
        cout << "This request already exists.\n";
        return;
    }
    requests[requestCount] = r;
    requestCount++;
    cout << "Request added to the waiting queue.\n";
}

void dequeueRequest() {
    if (queueEmpty()) {
        return;
    }
    for (int i = 0; i < requestCount - 1; i++) {
        requests[i] = requests[i + 1];
    }
    requestCount--;
}

RentalRequest peekRequest() {
    if (queueEmpty()) {
        return RentalRequest();
    }
    return requests[0];
}

int removeRequestsForPlate(string plate) {
    int removed = 0;
    int i = 0;
    while (i < requestCount) {
        if (requests[i].plate == plate) {
            for (int j = i; j < requestCount - 1; j++) {
                requests[j] = requests[j + 1];
            }
            requestCount--;
            removed++;
        }
        else {
            i++;
        }
    }
    return removed;
}

void displayRequests() {
    if (queueEmpty()) {
        cout << "No waiting requests.\n";
        return;
    }
    cout << "\n--- Waiting Requests (front first) ---\n";
    for (int i = 0; i < requestCount; i++) {
        RentalRequest r = requests[i];
        cout << i + 1 << ". Customer: " << r.customerName << " | Plate: " << r.plate
            << " | Days: " << r.days << "\n";
    }
    cout << "Requests: " << requestCount << "/" << MAX_QUEUE << "\n";
}

// Available cars linked list
struct CarNode {
    Car data;
    CarNode* next;
};

CarNode* head = NULL;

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

void deleteAvailableCar(string plate) {
    if (head == NULL) {
        return;
    }
    if (head->data.plate == plate) {
        CarNode* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    CarNode* previous = head;
    CarNode* current = head->next;
    while (current != NULL && current->data.plate != plate) {
        previous = current;
        current = current->next;
    }
    if (current != NULL) {
        previous->next = current->next;
        delete current;
    }
}

void displayAvailableCars() {
    if (head == NULL) {
        cout << "No available cars.\n";
        return;
    }
    cout << "\n--- Available Cars ---\n";
    CarNode* current = head;
    while (current != NULL) {
        printCar(current->data);
        cout << "\n";
        current = current->next;
    }
    cout << "Available cars: " << listSize() << "\n";
}

void freeList() {
    while (head != NULL) {
        CarNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// BST for all cars
struct BSTNode {
    Car data;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* root = NULL;

BSTNode* insertBST(BSTNode* node, Car car) {
    if (node == NULL) {
        BSTNode* newNode = new BSTNode;
        newNode->data = car;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }
    if (car.plate < node->data.plate) {
        node->left = insertBST(node->left, car);
    }
    else if (car.plate > node->data.plate) {
        node->right = insertBST(node->right, car);
    }
    return node;
}

BSTNode* searchBST(BSTNode* node, string plate) {
    while (node != NULL) {
        if (node->data.plate == plate) {
            return node;
        }
        if (plate < node->data.plate) {
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    return NULL;
}

BSTNode* deleteBST(BSTNode* node, string plate) {
    if (node == NULL) {
        return NULL;
    }
    if (plate < node->data.plate) {
        node->left = deleteBST(node->left, plate);
    }
    else if (plate > node->data.plate) {
        node->right = deleteBST(node->right, plate);
    }
    else {
        if (node->left == NULL) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == NULL) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        BSTNode* successor = node->right;
        while (successor->left != NULL) {
            successor = successor->left;
        }
        node->data = successor->data;
        node->right = deleteBST(node->right, successor->data.plate);
    }
    return node;
}

void printCarWithStatus(Car c) {
    printCar(c);
    if (c.rented) {
        cout << " | Rented by " << c.rentedBy << " (" << c.rentedDays << " days)";
    }
    else {
        cout << " | Available";
    }
    cout << "\n";
}

void inorderBST(BSTNode* node) {
    if (node == NULL) {
        return;
    }
    inorderBST(node->left);
    printCarWithStatus(node->data);
    inorderBST(node->right);
}

void preorderBST(BSTNode* node) {
    if (node == NULL) {
        return;
    }
    printCarWithStatus(node->data);
    preorderBST(node->left);
    preorderBST(node->right);
}

int countBST(BSTNode* node) {
    if (node == NULL) {
        return 0;
    }
    return 1 + countBST(node->left) + countBST(node->right);
}

void freeBST(BSTNode* node) {
    if (node == NULL) {
        return;
    }
    freeBST(node->left);
    freeBST(node->right);
    delete node;
}

// Sorting and searching
bool carGreater(Car a, Car b, int key) {
    if (key == 2 && a.model != b.model) {
        return a.model > b.model;
    }
    if (key == 3 && a.price != b.price) {
        return a.price > b.price;
    }
    return a.plate > b.plate;
}

void bubbleSort(Car cars[], int n, int key) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (carGreater(cars[j], cars[j + 1], key)) {
                Car temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
        }
    }
}

int binarySearch(Car cars[], int n, string plate, int& steps) {
    int low = 0;
    int high = n - 1;
    steps = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        steps++;
        if (cars[mid].plate == plate) {
            return mid;
        }
        if (plate < cars[mid].plate) {
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return -1;
}

int collectAvailableCars(Car cars[]) {
    int n = 0;
    CarNode* current = head;
    while (current != NULL) {
        cars[n] = current->data;
        n++;
        current = current->next;
    }
    return n;
}

void displaySortedAvailableCars() {
    if (head == NULL) {
        cout << "No available cars to sort.\n";
        return;
    }
    int key = readInt("Sort by: 1) Plate  2) Model  3) Price : ", 1, 3);
    if (key == -1) return;
    Car cars[MAX_CARS];
    int n = collectAvailableCars(cars);
    bubbleSort(cars, n, key);
    cout << "\n--- Available Cars Sorted (Bubble Sort) ---\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". ";
        printCar(cars[i]);
        cout << "\n";
    }
}

void binarySearchAvailableCar() {
    if (head == NULL) {
        cout << "No available cars to search.\n";
        return;
    }
    string plate = readPlate("Enter plate number: ");
    if (!cin) return;
    Car cars[MAX_CARS];
    int n = collectAvailableCars(cars);
    bubbleSort(cars, n, 1);
    int steps = 0;
    int index = binarySearch(cars, n, plate, steps);
    if (index == -1) {
        cout << "Plate " << plate << " is not available (" << steps << " comparisons).\n";
        return;
    }
    cout << "Found at position " << index + 1 << " of " << n
        << " after " << steps << " comparison(s).\n";
    printCar(cars[index]);
    cout << "\n";
}

void applyRent(BSTNode* node, string customerName, int days) {
    deleteAvailableCar(node->data.plate);
    node->data.rented = true;
    node->data.rentedBy = customerName;
    node->data.rentedDays = days;
}

void applyReturn(BSTNode* node) {
    node->data.rented = false;
    node->data.rentedBy = "";
    node->data.rentedDays = 0;
    insertAvailableCar(node->data);
}

bool addCar(string plate, string brand, string model, string type, double price, bool show) {
    if (countBST(root) >= MAX_CARS) {
        cout << "The fleet is full.\n";
        return false;
    }
    if (searchBST(root, plate) != NULL) {
        cout << "Plate already exists.\n";
        return false;
    }
    Car car = { plate, brand, model, type, price, false, "", 0 };
    root = insertBST(root, car);
    insertAvailableCar(car);
    if (show) {
        cout << "Car added.\n";
    }
    return true;
}

void removeCar(string plate) {
    BSTNode* node = searchBST(root, plate);
    if (node == NULL) {
        cout << "Car not found.\n";
        return;
    }
    if (node->data.rented) {
        cout << "This car is rented by " << node->data.rentedBy << ", return it first.\n";
        return;
    }
    deleteAvailableCar(plate);
    root = deleteBST(root, plate);
    int removed = removeRequestsForPlate(plate);
    cout << "Car removed.\n";
    if (removed > 0) {
        cout << removed << " waiting request(s) for this car were cancelled.\n";
    }
}

void updateCar(string plate) {
    BSTNode* node = searchBST(root, plate);
    if (node == NULL) {
        cout << "Car not found.\n";
        return;
    }
    string brand = readLine("New brand (empty = keep): ");
    string model = readLine("New model (empty = keep): ");
    string type = readLine("New type (empty = keep): ");
    if (!cin) return;
    if (brand != "") node->data.brand = brand;
    if (model != "") node->data.model = model;
    if (type != "") node->data.type = type;

    if (node->data.rented) {
        cout << "Cannot change the price while the car is rented.\n";
    }
    else {
        int change = readInt("Change price? (1 = yes, 0 = no): ", 0, 1);
        if (change == 1) {
            double price = readPrice("New price: ");
            if (price > 0) node->data.price = price;
        }
    }
    CarNode* listNode = searchAvailableCar(plate);
    if (listNode != NULL) {
        listNode->data = node->data;
    }
    cout << "Car updated.\n";
}

void startRental(BSTNode* node, string customerName, string plate, int days) {
    double cost = node->data.price * days;
    applyRent(node, customerName, days);
    pushHistory(plate, customerName, "RENTED", days, cost);
    cout << "Car rented. " << days << " day(s) x " << node->data.price << " = " << cost << "\n";
}

void rentCar(string customerName, string plate, int days) {
    BSTNode* node = searchBST(root, plate);
    if (node == NULL) {
        cout << "Car not found.\n";
        return;
    }
    if (node->data.rented && node->data.rentedBy == customerName) {
        cout << "You already rent this car.\n";
        return;
    }
    if (node->data.rented || countRequestsForPlate(plate) > 0) {
        cout << "Car is rented or has waiting customers.\n";
        RentalRequest r = { customerName, plate, days };
        enqueueRequest(r);
        return;
    }
    startRental(node, customerName, plate, days);
}

void returnCar(string customerName, string plate) {
    BSTNode* node = searchBST(root, plate);
    if (node == NULL) {
        cout << "Car not found.\n";
        return;
    }
    if (!node->data.rented) {
        cout << "This car is already available.\n";
        return;
    }
    if (node->data.rentedBy != customerName) {
        cout << "This car was rented by " << node->data.rentedBy << ", not " << customerName << ".\n";
        return;
    }
    int days = node->data.rentedDays;
    double cost = node->data.price * days;
    applyReturn(node);
    pushHistory(plate, customerName, "RETURNED", days, cost);
    cout << "Car returned. Invoice: " << days << " day(s) x " << node->data.price << " = " << cost << "\n";
    int waiting = countRequestsForPlate(plate);
    if (waiting > 0) {
        cout << waiting << " customer(s) are waiting for this car (use option 6).\n";
    }
}

void processNextRequest() {
    if (queueEmpty()) {
        cout << "No waiting requests.\n";
        return;
    }
    RentalRequest r = peekRequest();
    BSTNode* node = searchBST(root, r.plate);
    if (node == NULL) {
        cout << "The requested car does not exist. Request stays in the queue.\n";
        return;
    }
    if (node->data.rented) {
        cout << "The requested car is still rented. Request stays in the queue.\n";
        return;
    }
    dequeueRequest();
    startRental(node, r.customerName, r.plate, r.days);
}

void undoLastAction() {
    if (stackEmpty()) {
        cout << "Nothing to undo.\n";
        return;
    }
    RentalRecord r = peekHistory();
    popHistory();
    BSTNode* node = searchBST(root, r.plate);
    if (node == NULL) {
        cout << "The car was removed.\n";
        return;
    }
    if (r.action == "RENTED") {
        if (node->data.rented && node->data.rentedBy == r.customerName) {
            applyReturn(node);
            cout << "Rental cancelled.\n";
        }
        else {
            cout << "Cannot undo this rental.\n";
        }
    }
    else {
        if (!node->data.rented) {
            applyRent(node, r.customerName, r.days);
            cout << "Return cancelled.\n";
        }
        else {
            cout << "Cannot undo this return.\n";
        }
    }
}

void searchCarByPlate(string plate) {
    BSTNode* node = searchBST(root, plate);
    if (node == NULL) {
        cout << "Car not found.\n";
        return;
    }
    cout << "\nCar found in the BST:\n";
    printCarWithStatus(node->data);
}

void peekStatus() {
    if (!stackEmpty()) {
        RentalRecord r = peekHistory();
        cout << "Last action (stack top): " << r.action << " | " << r.plate << " | " << r.customerName << "\n";
    }
    else {
        cout << "Last action (stack top): none.\n";
    }
    if (!queueEmpty()) {
        RentalRequest q = peekRequest();
        cout << "Next request (queue front): " << q.customerName << " | " << q.plate << "\n";
    }
    else {
        cout << "Next request (queue front): none.\n";
    }
}

void displayAllCarsInBST() {
    if (root == NULL) {
        cout << "No cars in the BST.\n";
        return;
    }
    cout << "\n--- BST Inorder (sorted by plate) ---\n";
    inorderBST(root);
    cout << "\n--- BST Preorder ---\n";
    preorderBST(root);
}

void displayStatus() {
    int total = countBST(root);
    int available = listSize();
    cout << "\n--- System Status ---\n";
    cout << "Total cars (BST)         : " << total << "/" << MAX_CARS << "\n";
    cout << "Available cars (list)    : " << available << "\n";
    cout << "Rented cars              : " << total - available << "\n";
    cout << "History records (stack)  : " << historyTop + 1 << "/" << MAX_STACK << "\n";
    cout << "Waiting requests (queue) : " << requestCount << "/" << MAX_QUEUE << "\n";
}

void loadSampleData() {
    addCar("CCC103", "Kia", "Picanto", "Hatchback", 300, false);
    addCar("AAA101", "Toyota", "Corolla", "Sedan", 450, false);
    addCar("BBB102", "Hyundai", "Tucson", "SUV", 650, false);
    addCar("MMM203", "BMW", "X5", "SUV", 1200, false);
    addCar("HHH202", "Nissan", "Sunny", "Sedan", 400, false);
    cout << "Sample cars loaded.\n";
}

void displayMenu() {
    cout << "\n====================================\n";
    cout << "       CAR RENTAL COUNTER\n";
    cout << "====================================\n";
    cout << " 1. Add Car\n";
    cout << " 2. Remove Car\n";
    cout << " 3. Update Car\n";
    cout << " 4. Rent Car\n";
    cout << " 5. Return Car\n";
    cout << " 6. Process Next Waiting Request\n";
    cout << " 7. Undo Last Rent/Return\n";
    cout << " 8. Search Car by Plate (BST)\n";
    cout << " 9. Display Available Cars (Linked List)\n";
    cout << "10. Display Available Cars Sorted (Bubble Sort)\n";
    cout << "11. Binary Search Available Car by Plate\n";
    cout << "12. Display Rental History (Stack)\n";
    cout << "13. Peek: Last Action / Next Request\n";
    cout << "14. Display Waiting Requests (Queue)\n";
    cout << "15. Display All Cars Using BST\n";
    cout << "16. System Status\n";
    cout << "17. Load Sample Data\n";
    cout << " 0. Exit\n";
}

int main() {
    int choice = -1;
    while (cin && choice != 0) {
        displayMenu();
        choice = readInt("Enter your choice: ", 0, 17);
        if (!cin) break;

        if (choice == 1) {
            string plate = readPlate("Plate number: ");
            string brand = readText("Brand: ");
            string model = readText("Model: ");
            string type = readText("Type: ");
            double price = readPrice("Daily price: ");
            if (!cin) break;
            addCar(plate, brand, model, type, price, true);
        }
        else if (choice == 2) {
            removeCar(readPlate("Plate number: "));
        }
        else if (choice == 3) {
            updateCar(readPlate("Plate number: "));
        }
        else if (choice == 4) {
            string name = readText("Customer name: ");
            string plate = readPlate("Plate number: ");
            int days = readInt("Number of days (1-365): ", 1, 365);
            if (!cin) break;
            rentCar(name, plate, days);
        }
        else if (choice == 5) {
            string name = readText("Customer name: ");
            string plate = readPlate("Plate number: ");
            if (!cin) break;
            returnCar(name, plate);
        }
        else if (choice == 6) {
            processNextRequest();
        }
        else if (choice == 7) {
            undoLastAction();
        }
        else if (choice == 8) {
            searchCarByPlate(readPlate("Plate number: "));
        }
        else if (choice == 9) {
            displayAvailableCars();
        }
        else if (choice == 10) {
            displaySortedAvailableCars();
        }
        else if (choice == 11) {
            binarySearchAvailableCar();
        }
        else if (choice == 12) {
            displayHistory();
        }
        else if (choice == 13) {
            peekStatus();
        }
        else if (choice == 14) {
            displayRequests();
        }
        else if (choice == 15) {
            displayAllCarsInBST();
        }
        else if (choice == 16) {
            displayStatus();
        }
        else if (choice == 17) {
            loadSampleData();
        }
        else if (choice == 0) {
            cout << "Goodbye!\n";
        }
    }
    freeList();
    freeBST(root);
    return 0;
}
