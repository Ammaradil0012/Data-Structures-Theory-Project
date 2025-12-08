#include <iostream>
#include <string>
#include <limits>
#include <chrono>
#include <fstream>      // <<------ FILE HANDLING
using namespace std;

/* --------------------------- DEVICE CLASS --------------------------- */
class Device {
public:
    string name;
    int power;
    bool status;

    Device() {
        name = "";
        power = 0;
        status = false;
    }

    Device(string n, int p, bool s = false) {
        name = n;
        power = p;
        status = s;
    }
};

/* ----------------------------- BST NODE ----------------------------- */
class Node {
public:
    Device device;
    Node* left;
    Node* right;

    Node(Device d) {
        device = d;
        left = right = NULL;
    }
};

/* ----------------------------- BST CLASS ----------------------------- */
class BST {
public:
    Node* root;

    BST() { root = NULL; }

    Node* insert(Node* root, Device d) {
        if (root == NULL)
            return new Node(d);

        if (d.power < root->device.power)
            root->left = insert(root->left, d);
        else
            root->right = insert(root->right, d);

        return root;
    }

    void inorder(Node* root) {
        if (root != NULL) {
            inorder(root->left);
            cout << root->device.name << " (" << root->device.power << "W) "
                 << (root->device.status ? "[ON]" : "[OFF]") << "\n";
            inorder(root->right);
        }
    }

    Node* searchDevice(Node* root, string name) {
        if (root == NULL) return NULL;
        if (root->device.name == name) return root;

        Node* left = searchDevice(root->left, name);
        if (left) return left;

        return searchDevice(root->right, name);
    }

    Node* findMin(Node* root) {
        while (root->left != NULL) root = root->left;
        return root;
    }

    Node* deleteDevice(Node* root, string name) {
        if (root == NULL) return NULL;

        if (root->device.name == name) {
            if (root->left == NULL) {
                Node* temp = root->right;
                delete root;
                return temp;
            }
            if (root->right == NULL) {
                Node* temp = root->left;
                delete root;
                return temp;
            }
            Node* succ = findMin(root->right);
            root->device = succ->device;
            root->right = deleteDevice(root->right, succ->device.name);
            return root;
        }

        root->left = deleteDevice(root->left, name);
        root->right = deleteDevice(root->right, name);
        return root;
    }
};

/* ----------------------------- QUEUE CLASS ----------------------------- */
class Queue {
    int front, rear, size;
    Device* arr;
    int capacity;

public:
    Queue(int c = 10) {
        capacity = c;
        arr = new Device[capacity];
        front = rear = size = 0;
    }

    bool isEmpty() { return size == 0; }

    void enqueue(Device d) {
        if (size == capacity) return;
        arr[rear] = d;
        rear = (rear + 1) % capacity;
        size++;
    }

    Device dequeue() {
        Device temp;
        if (size == 0) return temp;
        temp = arr[front];
        front = (front + 1) % capacity;
        size--;
        return temp;
    }

    void optimizePowerUsage() {
        cout << "\n--- Queue Optimization ---\n";
        while (!isEmpty()) {
            Device d = dequeue();
            if (d.power > 100)
                cout << "Turning OFF high power device: " << d.name << "\n";
        }
    }
};

/* ------------------------------ MIN HEAP ------------------------------ */
class Heap {
    Device* arr;
    int size;
    int capacity;

public:
    Heap(int c = 20) {
        capacity = c;
        arr = new Device[capacity];
        size = 0;
    }

    void insert(Device d) {
        if (size == capacity) return;

        arr[size] = d;
        int i = size;
        size++;

        while (i > 0 && arr[i].power < arr[(i - 1) / 2].power) {
            Device temp = arr[i];
            arr[i] = arr[(i - 1) / 2];
            arr[(i - 1) / 2] = temp;
            i = (i - 1) / 2;
        }
    }

    Device getMin() {
        Device empty;
        if (size == 0) return empty;
        return arr[0];
    }
};

/* ----------------------------- HASH TABLE ----------------------------- */
class HashTable {
    Device* table;
    int capacity;

public:
    HashTable(int c = 20) {
        capacity = c;
        table = new Device[capacity];
    }

    int hashFunc(string s) {
        int sum = 0;
        for (char ch : s) sum += ch;
        return sum % capacity;
    }

    bool exists(string name) {
        int index = hashFunc(name);
        int start = index;

        while (table[index].name != "") {
            if (table[index].name == name)
                return true;
            index = (index + 1) % capacity;
            if (index == start) break;
        }
        return false;
    }

    void insert(Device d) {
        int index = hashFunc(d.name);
        while (table[index].name != "")
            index = (index + 1) % capacity;
        table[index] = d;
    }

    void updateStatus(string name, bool s) {
        int index = hashFunc(name);
        int start = index;

        while (table[index].name != "") {
            if (table[index].name == name) {
                table[index].status = s;
                return;
            }
            index = (index + 1) % capacity;
            if (index == start) break;
        }
    }
};

/* --------------------------- SMART HOME SYSTEM --------------------------- */
class SmartHomeSystem {
public:
    BST bst;
    Queue q;
    Heap heap;
    HashTable ht;

    SmartHomeSystem() : q(10), heap(20), ht(20) {}

    /* ---------------------- FILE SAVE FUNCTION ---------------------- */
    void saveToFile() {
        ofstream file("devices.txt");
        if (!file) return;

        saveNode(bst.root, file);
        file.close();
    }

    void saveNode(Node* root, ofstream& file) {
        if (root == NULL) return;

        file << root->device.name << "," 
             << root->device.power << "," 
             << root->device.status << "\n";

        saveNode(root->left, file);
        saveNode(root->right, file);
    }

    /* ---------------------- FILE LOAD FUNCTION ---------------------- */
    void loadFromFile() {
        ifstream file("devices.txt");
        if (!file) return;

        string name;
        int power;
        int status;

        while (file >> name) {
            char comma;
            file >> comma >> power >> comma >> status;
            Device d(name, power, status);

            bst.root = bst.insert(bst.root, d);
            ht.insert(d);
            heap.insert(d);
            q.enqueue(d);
        }
        file.close();
    }

    /* ----------------------------- ORIGINAL FUNCTIONS ----------------------------- */

    void addDevice(string name, int power) {
        if (name == "") {
            cout << "Invalid name.\n";
            return;
        }
        if (power <= 0) {
            cout << "Power must be positive.\n";
            return;
        }
        if (ht.exists(name)) {
            cout << "Device already exists.\n";
            return;
        }

        Device d(name, power);
        bst.root = bst.insert(bst.root, d);
        ht.insert(d);
        heap.insert(d);
        q.enqueue(d);

        saveToFile();  // FILE UPDATE

        cout << "Device added.\n";
    }

    void deleteDevice(string name) {
        if (!ht.exists(name)) {
            cout << "Not found.\n";
            return;
        }
        bst.root = bst.deleteDevice(bst.root, name);

        saveToFile();  // FILE UPDATE

        cout << "Deleted.\n";
    }

    void turnOnDevice(string name) {
        if (!ht.exists(name)) {
            cout << "Not found.\n";
            return;
        }
        ht.updateStatus(name, true);

        saveToFile();  // FILE UPDATE
        cout << "Turned ON.\n";
    }

    void turnOffDevice(string name) {
        if (!ht.exists(name)) {
            cout << "Not found.\n";
            return;
        }
        ht.updateStatus(name, false);

        saveToFile();  // FILE UPDATE
        cout << "Turned OFF.\n";
    }

    void showAllDevices() {
        cout << "\n--- Device List (Sorted by Power) ---\n";
        bst.inorder(bst.root);
    }

    void autoOptimize() {
        cout << "\n--- Auto Optimization ---\n";
        Device d = heap.getMin();
        if (d.name == "") {
            cout << "No devices.\n";
            return;
        }
        cout << "Lowest power device: " << d.name << "\n";
        q.optimizePowerUsage();
    }
};

/* ----------------------------- MAIN FUNCTION ----------------------------- */
int main() {
    SmartHomeSystem system;

    system.loadFromFile();   // <<---------------- LOAD DEVICES ON STARTUP

    int choice;
    string name;
    int power;

    while (true) {
        cout << "\n--- Smart Home Energy Optimization ---\n";
        cout << "1. Add Device\n";
        cout << "2. Show All Devices\n";
        cout << "3. Turn ON Device\n";
        cout << "4. Turn OFF Device\n";
        cout << "5. Auto Optimize\n";
        cout << "6. Delete Device\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter a valid number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

        case 1: {
            cout << "Device name: ";
            getline(cin, name);

            while (true) {
                cout << "Power: ";
                if (cin >> power && power > 0) break;
                cout << "Power must be positive.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            auto start = chrono::high_resolution_clock::now();
            system.addDevice(name, power);
            auto end = chrono::high_resolution_clock::now();
            cout << "[Time: "
                 << chrono::duration_cast<chrono::nanoseconds>(end - start).count()
                 << " ns]\n";
            break;
        }

        case 2: {
            auto start = chrono::high_resolution_clock::now();
            system.showAllDevices();
            auto end = chrono::high_resolution_clock::now();
            cout << "[Time: "
                 << chrono::duration_cast<chrono::nanoseconds>(end - start).count()
                 << " ns]\n";
            break;
        }

        case 3:
            cout << "Name: ";
            getline(cin, name);
            system.turnOnDevice(name);
            break;

        case 4:
            cout << "Name: ";
            getline(cin, name);
            system.turnOffDevice(name);
            break;

        case 5: {
            auto start = chrono::high_resolution_clock::now();
            system.autoOptimize();
            auto end = chrono::high_resolution_clock::now();
            cout << "[Optimization Time: "
                 << chrono::duration_cast<chrono::nanoseconds>(end - start).count()
                 << " ns]\n";
            break;
        }

        case 6:
            cout << "Name: ";
            getline(cin, name);
            system.deleteDevice(name);
            break;

        case 7:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice.\n";
        }
    }
}
