#include <iostream>
#include <string>
using namespace std;

struct car {
    string plate;
    string brand;
    string model;
    string type;
    double price;
    bool rented;
    string renter;
    int rentdays;
};

struct record {
    string plate;
    string customer;
    string action;
    int days;
    double total;
};

struct request {
    string customer;
    string plate;
    int days;
};

const int maxcars = 100;
const int maxhistory = 20;
const int maxrequests = 20;

string getplate() {
    string plate;
    cout << "Plate number: ";
    cin >> plate;
    int n = plate.length();
    for (int i = 0; i < n; i++) {
        if (plate[i] >= 'a' && plate[i] <= 'z')
            plate[i] = plate[i] - 'a' + 'A';
    }
    return plate;
}

void printcar(car c) {
    cout << "Plate: " << c.plate << " | Brand: " << c.brand
        << " | Model: " << c.model << " | Type: " << c.type
        << " | Price: " << c.price;
}

// stack
record history[maxhistory];
int top = -1;

bool stackempty() {
    if (top == -1)
        return true;
    else
        return false;
}

bool stackfull() {
    if (top == maxhistory - 1)
        return true;
    else
        return false;
}

void push(string plate, string customer, string action, int days, double total) {
    if (stackfull()) {
        cout << "History is full, oldest record removed." << endl;
        for (int i = 0; i < top; i++) {
            history[i] = history[i + 1];
        }
        top--;
    }
    top++;
    history[top].plate = plate;
    history[top].customer = customer;
    history[top].action = action;
    history[top].days = days;
    history[top].total = total;
}

void pop() {
    if (!stackempty()) {
        top--;
    }
}

record peek() {
    return history[top];
}

void displaystack() {
    if (stackempty()) {
        cout << "History is empty." << endl;
        return;
    }
    cout << "\n--- Rental History (newest first) ---" << endl;
    for (int i = top; i >= 0; i--) {
        record r = history[i];
        cout << "Plate: " << r.plate << " | Customer: " << r.customer
            << " | Action: " << r.action << " | Days: " << r.days
            << " | Total: " << r.total << endl;
    }
    cout << "Records: " << top + 1 << "/" << maxhistory << endl;
}

// queue
request requests[maxrequests];
int front = -1, rear = -1;

bool queueempty() {
    if (front == -1)
        return true;
    else
        return false;
}

int queuesize() {
    if (queueempty())
        return 0;
    else
        return rear - front + 1;
}

bool queuefull() {
    if (queuesize() == maxrequests)
        return true;
    else
        return false;
}

bool hasrequest(string customer, string plate) {
    if (!queueempty()) {
        for (int i = front; i <= rear; i++) {
            if (requests[i].customer == customer && requests[i].plate == plate)
                return true;
        }
    }
    return false;
}

int countwaiting(string plate) {
    int count = 0;
    if (!queueempty()) {
        for (int i = front; i <= rear; i++) {
            if (requests[i].plate == plate)
                count++;
        }
    }
    return count;
}

void enqueue(request r) {
    if (queuefull()) {
        cout << "Queue overflow" << endl;
        return;
    }
    if (hasrequest(r.customer, r.plate)) {
        cout << "This request already exists." << endl;
        return;
    }
    if (rear == maxrequests - 1) {
        int n = queuesize();
        for (int i = 0; i < n; i++)
            requests[i] = requests[front + i];
        front = 0;
        rear = n - 1;
    }
    if (front == -1)
        front = 0;
    rear++;
    requests[rear] = r;
    cout << "Request added to the waiting queue." << endl;
}

void dequeue() {
    if (queueempty()) {
        cout << "Queue underflow" << endl;
        return;
    }
    front++;
    if (front > rear) {
        front = -1;
        rear = -1;
    }
}

request peekqueue() {
    return requests[front];
}

int clearrequests(string plate) {
    if (queueempty())
        return 0;
    int count = 0;
    int i = front;
    while (i <= rear) {
        if (requests[i].plate == plate) {
            for (int j = i; j < rear; j++)
                requests[j] = requests[j + 1];
            rear--;
            count++;
        }
        else
            i++;
    }
    if (front > rear) {
        front = -1;
        rear = -1;
    }
    return count;
}

void displayqueue() {
    if (queueempty()) {
        cout << "No waiting requests." << endl;
        return;
    }
    cout << "Waiting Requests" << endl;
    for (int i = front; i <= rear; i++) {
        cout << i - front + 1 << ". Customer: " << requests[i].customer
             << " | Plate: " << requests[i].plate
             << " | Days: " << requests[i].days << endl;
    }
    cout << "Requests: " << queuesize() << "/" << maxrequests << endl;
}

// linked lists
struct listnode {
    car data;
    listnode* next;
};

listnode* head = NULL;

int countlist() {
    int count = 0;
    listnode* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

void insertlist(car c) {
    listnode* newnode = new listnode;
    newnode->data = c;
    newnode->next = NULL;
    if (head == NULL) {
        head = newnode;
        return;
    }
    listnode* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newnode;
}

listnode* searchlist(string plate) {
    listnode* temp = head;
    while (temp != NULL) {
        if (temp->data.plate == plate) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void deletelist(string plate) {
    if (head == NULL) {
        return;
    }
    if (head->data.plate == plate) {
        listnode* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    listnode* prev = head;
    listnode* temp = head->next;
    while (temp != NULL && temp->data.plate != plate) {
        prev = temp;
        temp = temp->next;
    }
    if (temp != NULL) {
        prev->next = temp->next;
        delete temp;
    }
}

void displaylist() {
    if (head == NULL) {
        cout << "No available cars." << endl;
        return;
    }
    cout << "\n--- Available Cars ---" << endl;
    listnode* temp = head;
    while (temp != NULL) {
        printcar(temp->data);
        cout << endl;
        temp = temp->next;
    }
    cout << "Available cars: " << countlist() << endl;
}

void clearlist() {
    while (head != NULL) {
        listnode* temp = head;
        head = head->next;
        delete temp;
    }
}

// bst
struct treenode {
    car data;
    treenode* left;
    treenode* right;
};

treenode* root = NULL;

treenode* insert(treenode* node, car c) {
    if (node == NULL) {
        treenode* newnode = new treenode;
        newnode->data = c;
        newnode->left = NULL;
        newnode->right = NULL;
        return newnode;
    }
    if (c.plate < node->data.plate) {
        node->left = insert(node->left, c);
    }
    else if (c.plate > node->data.plate) {
        node->right = insert(node->right, c);
    }
    return node;
}

treenode* search(treenode* root, string plate) {
    if (root == NULL)
        return NULL;
    if (root->data.plate == plate)
        return root;
    if (plate < root->data.plate)
        return search(root->left, plate);
    else
        return search(root->right, plate);
}

treenode* deletenode(treenode* node, string plate) {
    if (node == NULL) {
        return NULL;
    }
    if (plate < node->data.plate) {
        node->left = deletenode(node->left, plate);
    }
    else if (plate > node->data.plate) {
        node->right = deletenode(node->right, plate);
    }
    else {
        if (node->left == NULL) {
            treenode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == NULL) {
            treenode* temp = node->left;
            delete node;
            return temp;
        }
        treenode* smallest = node->right;
        while (smallest->left != NULL) {
            smallest = smallest->left;
        }
        node->data = smallest->data;
        node->right = deletenode(node->right, smallest->data.plate);
    }
    return node;
}

void printstatus(car c) {
    printcar(c);
    if (c.rented) {
        cout << " | Rented by " << c.renter << " (" << c.rentdays << " days)";
    }
    else {
        cout << " | Available";
    }
    cout << endl;
}

void inorder(treenode* node) {
    if (node == NULL) {
        return;
    }
    inorder(node->left);
    printstatus(node->data);
    inorder(node->right);
}

void preorder(treenode* node) {
    if (node == NULL) {
        return;
    }
    printstatus(node->data);
    preorder(node->left);
    preorder(node->right);
}

int counttree(treenode* node) {
    if (node == NULL) {
        return 0;
    }
    return 1 + counttree(node->left) + counttree(node->right);
}

void cleartree(treenode* node) {
    if (node == NULL) {
        return;
    }
    cleartree(node->left);
    cleartree(node->right);
    delete node;
}

// sorting and search
void bubblesort(car cars[], int n, int key) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool change = false;
            if (key == 1)
                change = cars[j].plate > cars[j + 1].plate;
            else if (key == 2)
                change = cars[j].model > cars[j + 1].model;
            else
                change = cars[j].price > cars[j + 1].price;
            if (change) {
                car temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
        }
    }
}




int copycars(car cars[]) {
    int n = 0;
    listnode* temp = head;
    while (temp != NULL) {
        cars[n] = temp->data;
        n++;
        temp = temp->next;
    }
    return n;
}

void showsorted() {
    if (head == NULL) {
        cout << "No available cars to sort." << endl;
        return;
    }
    int key;
    cout << "Sort by: 1) Plate  2) Model  3) Price: ";
    if (!(cin >> key)) return;
    if (key < 1 || key > 3) {
        cout << "Invalid choice" << endl;
        return;
    }
    car cars[maxcars];
    int n = copycars(cars);
    bubblesort(cars, n, key);
    cout << "\n--- Available Cars Sorted (Bubble Sort) ---" << endl;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". ";
        printcar(cars[i]);
        cout << endl;
    }
}

void searchavailable() {
    string plate = getplate();
    if (!cin) return;
    listnode* temp = searchlist(plate);
    if (temp == NULL)
        cout << "Car is not available." << endl;
    else {
        cout << "Car found in the linked list:" << endl;
        printcar(temp->data);
        cout << endl;
    }
}

void setrented(treenode* node, string customer, int days) {
    deletelist(node->data.plate);
    node->data.rented = true;
    node->data.renter = customer;
    node->data.rentdays = days;
}

void setavailable(treenode* node) {
    node->data.rented = false;
    node->data.renter = "";
    node->data.rentdays = 0;
    insertlist(node->data);
}

bool addcar(string plate, string brand, string model, string type, double price, bool show) {
    if (counttree(root) >= maxcars) {
        cout << "The fleet is full." << endl;
        return false;
    }
    if (search(root, plate) != NULL) {
        cout << "Plate already exists." << endl;
        return false;
    }
    car c;
    c.plate = plate;
    c.brand = brand;
    c.model = model;
    c.type = type;
    c.price = price;
    c.rented = false;
    c.renter = "";
    c.rentdays = 0;
    root = insert(root, c);
    insertlist(c);
    if (show) {
        cout << "Car added." << endl;
    }
    return true;
}

void removecar(string plate) {
    treenode* node = search(root, plate);
    if (node == NULL) {
        cout << "Car not found." << endl;
        return;
    }
    if (node->data.rented) {
        cout << "This car is rented by " << node->data.renter << ", return it first." << endl;
        return;
    }
    deletelist(plate);
    root = deletenode(root, plate);
    int removed = clearrequests(plate);
    cout << "Car removed." << endl;
    if (removed > 0) {
        cout << removed << " waiting request(s) for this car were cancelled." << endl;
    }
}

void editcar(string plate) {
    treenode* node = search(root, plate);
    if (node == NULL) {
        cout << "Car not found." << endl;
        return;
    }
    string brand, model, type;
    cout << "New brand (0 to keep): ";
    cin >> brand;
    cout << "New model (0 to keep): ";
    cin >> model;
    cout << "New type (0 to keep): ";
    cin >> type;
    if (!cin) return;
    if (brand != "0") node->data.brand = brand;
    if (model != "0") node->data.model = model;
    if (type != "0") node->data.type = type;
    if (node->data.rented) {
        cout << "Cannot change the price while the car is rented." << endl;
    }
    else {
        double price;
        cout << "New daily price (0 to keep): ";
        if (cin >> price) {
            if (price > 0)
                node->data.price = price;
            else if (price < 0)
                cout << "Invalid price" << endl;
        }
    }
    listnode* temp = searchlist(plate);
    if (temp != NULL)
        temp->data = node->data;
    cout << "Car updated." << endl;
}

void startrent(treenode* node, string customer, string plate, int days) {
    double cost = node->data.price * days;
    setrented(node, customer, days);
    push(plate, customer, "RENTED", days, cost);
    cout << "Car rented. " << days << " day(s) x " << node->data.price << " = " << cost << endl;
}

void rent(string customer, string plate, int days) {
    treenode* node = search(root, plate);
    if (node == NULL) {
        cout << "Car not found." << endl;
        return;
    }
    if (node->data.rented && node->data.renter == customer) {
        cout << "You already rent this car." << endl;
        return;
    }
    if (node->data.rented || countwaiting(plate) > 0) {
        cout << "Car is rented or has waiting customers." << endl;
        request r;
        r.customer = customer;
        r.plate = plate;
        r.days = days;
        enqueue(r);
        return;
    }
    startrent(node, customer, plate, days);
}

void returncar(string customer, string plate) {
    treenode* node = search(root, plate);
    if (node == NULL) {
        cout << "Car not found." << endl;
        return;
    }
    if (!node->data.rented) {
        cout << "This car is already available." << endl;
        return;
    }
    if (node->data.renter != customer) {
        cout << "This car was rented by " << node->data.renter << ", not " << customer << "." << endl;
        return;
    }
    int days = node->data.rentdays;
    double cost = node->data.price * days;
    setavailable(node);
    push(plate, customer, "RETURNED", days, cost);
    cout << "Car returned. Invoice: " << days << " day(s) x " << node->data.price << " = " << cost << endl;
    int waiting = countwaiting(plate);
    if (waiting > 0) {
        cout << waiting << " customer(s) are waiting for this car (use option 6)." << endl;
    }
}


void nextrequest() {
    if (queueempty()) {
        cout << "No waiting requests." << endl;
        return;
    }
    request r = peekqueue();
    treenode* node = search(root, r.plate);
    if (node == NULL) {
        cout << "The requested car does not exist. Request stays in the queue." << endl;
        return;
    }
    if (node->data.rented) {
        cout << "The requested car is still rented. Request stays in the queue." << endl;
        return;
    }
    dequeue();
    startrent(node, r.customer, r.plate, r.days);
}


void undo() {
    if (stackempty()) {
        cout << "Nothing to undo." << endl;
        return;
    }
    record r = peek();
    treenode* node = search(root, r.plate);
    if (node == NULL) {
        pop();
        cout << "The car was removed." << endl;
        return;
    }
    if (r.action == "RENTED") {
        if (node->data.rented && node->data.renter == r.customer) {
            setavailable(node);
            pop();
            cout << "Rental cancelled." << endl;
        }
        else {
            cout << "Cannot undo this rental." << endl;
        }
    }
    else {
        if (!node->data.rented) {
            setrented(node, r.customer, r.days);
            pop();
            cout << "Return cancelled." << endl;
        }
        else {
            cout << "Cannot undo this return." << endl;
        }
    }
}


void searchcar(string plate) {
    treenode* node = search(root, plate);
    if (node == NULL) {
        cout << "Car not found." << endl;
        return;
    }
    cout << "\nCar found in the BST:" << endl;
    printstatus(node->data);
}

void showfirst() {
    if (!stackempty()) {
        record r = peek();
        cout << "Last action (stack top): " << r.action << " | " << r.plate << " | " << r.customer << endl;
    }
    else {
        cout << "Last action (stack top): none." << endl;
    }
    if (!queueempty()) {
        request req = peekqueue();
        cout << "Next request (queue front): " << req.customer << " | " << req.plate << endl;
    }
    else {
        cout << "Next request (queue front): none." << endl;
    }
}

void showtree() {
    if (root == NULL) {
        cout << "No cars in the BST." << endl;
        return;
    }
    cout << "\n--- BST Inorder (sorted by plate) ---" << endl;
    inorder(root);
    cout << "\n--- BST Preorder ---" << endl;
    preorder(root);
}

void systemstatus() {
    int total = counttree(root);
    int available = countlist();
    cout << "\n--- System Status ---" << endl;
    cout << "Total cars (BST)         : " << total << "/" << maxcars << endl;
    cout << "Available cars (list)    : " << available << endl;
    cout << "Rented cars              : " << total - available << endl;
    cout << "History records (stack)  : " << top + 1 << "/" << maxhistory << endl;
    cout << "Waiting requests (queue) : " << queuesize() << "/" << maxrequests << endl;
}

void samplecars() {
    addcar("CCC103", "Kia", "Picanto", "Hatchback", 300, false);
    addcar("AAA101", "Toyota", "Corolla", "Sedan", 450, false);
    addcar("BBB102", "Hyundai", "Tucson", "SUV", 650, false);
    addcar("MMM203", "BMW", "X5", "SUV", 1200, false);
    addcar("GGG202", "peugeot", "406", "Sedan", 700, false);
    cout << "Sample cars loaded." << endl;
}
// the console menue interface 
void menu() {
    cout << "\n**************************************" << endl;
    cout << "       CAR RENTAL COUNTER" << endl;
    cout << "**************************************" << endl;
    cout << " (1) Add Car" << endl;
    cout << " (2) Remove Car" << endl;
    cout << " (3) Update Car" << endl;
    cout << " (4) Rent Car" << endl;
    cout << " (5) Return Car" << endl;
    cout << " (6) Process Next Waiting Request" << endl;
    cout << " (7) Undo Last Rent/Return" << endl;
    cout << " (8) Search Car by Plate (BST)" << endl;
    cout << " (9) Display Available Cars (Linked List)" << endl;
    cout << "(10) Display Available Cars Sorted (Bubble Sort)" << endl;
    cout << "(11) Search Available Car by Plate (Linked List)" << endl;
    cout << "(12) Display Rental History (Stack)" << endl;
    cout << "(13) Peek: Last Action / Next Request" << endl;
    cout << "(14) Display Waiting Requests (Queue)" << endl;
    cout << "(15) Display All Cars Using BST" << endl;
    cout << "(16) System Status" << endl;
    cout << "(17) Load Sample Data" << endl;
    cout << " (0) Exit" << endl;
}

int main() {
    int choice;
    string plate, brand, model, type, name;
    double price;
    int days;
    do {
        menu();
        cout << "select your service : ";
        if (!(cin >> choice))
            break;
        switch (choice) {
        case 1:
            plate = getplate();
            cout << "Brand: ";
            cin >> brand;
            cout << "Model: ";
            cin >> model;
            cout << "Type: ";
            cin >> type;
            cout << "Daily price: ";
            if (!(cin >> price)) break;
            if (price > 0)
                addcar(plate, brand, model, type, price, true);
            else
                cout << "Enter a positive price." << endl;
            break;
        case 2:
            plate = getplate();
            if (cin) removecar(plate);
            break;
        case 3:
            plate = getplate();
            if (cin) editcar(plate);
            break;
        case 4:
            cout << "Customer name: ";
            cin >> name;
            plate = getplate();
            cout << "Number of days (1-365): ";
            if (!(cin >> days)) break;
            if (days >= 1 && days <= 365)
                rent(name, plate, days);
            else
                cout << "Invalid number of days" << endl;
            break;
        case 5:
            cout << "Customer name: ";
            cin >> name;
            plate = getplate();
            if (cin) returncar(name, plate);
            break;
        case 6:
            nextrequest();
            break;
        case 7:
            undo();
            break;
        case 8:
            plate = getplate();
            if (cin) searchcar(plate);
            break;
        case 9:
            displaylist();
            break;
        case 10:
            showsorted();
            break;
        case 11:
            searchavailable();
            break;
        case 12:
            displaystack();
            break;
        case 13:
            showfirst();
            break;
        case 14:
            displayqueue();
            break;
        case 15:
            showtree();
            break;
        case 16:
            systemstatus();
            break;
        case 17:
            samplecars();
            break;
        case 0:
            cout << "Thanks for using our software!" << endl;
            break;
        default:
            cout << "wrong choice" << endl;
        }
    } while (cin && choice != 0);
    clearlist();
    cleartree(root);
    return 0;
}
