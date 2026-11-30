#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_FIELDS = 40;
const int MAX_HISTORY = 80;

// ------------------------------------------------------------
// BASIC FARM FIELD RECORD
// ------------------------------------------------------------
class Field {
public:
    int id;
    char name[40];
    char crop[30];
    char soilType[30];
    float area;
    float moisture;
    float temperature;
    float humidity;
    float rainfall;
    char health[20];

    Field() {
        id = 0;
        strcpy(name, "");
        strcpy(crop, "");
        strcpy(soilType, "");
        area = 0;
        moisture = 0;
        temperature = 0;
        humidity = 0;
        rainfall = 0;
        strcpy(health, "Unknown");
    }

    void display() const {
        cout << "Field ID: " << id
             << " | Name: " << name
             << " | Crop: " << crop
             << " | Soil: " << soilType
             << " | Area: " << area << " acres"
             << " | Moisture: " << moisture << "%"
             << " | Temp: " << temperature << " C"
             << " | Humidity: " << humidity << "%"
             << " | Rainfall: " << rainfall << " mm"
             << " | Health: " << health << endl;
    }
};

// ------------------------------------------------------------
// BASIC ALERT RECORD
// Later this will be used by Max Heap.
// ------------------------------------------------------------
class Alert {
public:
    int fieldId;
    int priority;
    char message[100];

    Alert() {
        fieldId = 0;
        priority = 0;
        strcpy(message, "");
    }
};

// ------------------------------------------------------------
// BASIC IRRIGATION REQUEST RECORD
// Later this will be used by Circular Queue.
// ------------------------------------------------------------
class IrrigationRequest {
public:
    int fieldId;
    char fieldName[40];
    int minutes;

    IrrigationRequest() {
        fieldId = 0;
        strcpy(fieldName, "");
        minutes = 0;
    }
};

// ============================================================
// BINARY SEARCH TREE - FIELD RECORDS
// Complete operations:
// Insert, Search, Update, Delete, Inorder, Height, Count,
// Search Path and Comparison Count
// ============================================================
class FieldBST {
private:
    class Node {
    public:
        Field data;
        Node* left;
        Node* right;

        Node(Field f) {
            data = f;
            left = NULL;
            right = NULL;
        }
    };

    Node* root;

    Node* insertNode(Node* node, Field f) {
        if (node == NULL)
            return new Node(f);

        if (f.id < node->data.id)
            node->left = insertNode(node->left, f);
        else if (f.id > node->data.id)
            node->right = insertNode(node->right, f);

        return node;
    }

    Node* minimumNode(Node* node) {
        Node* current = node;

        while (current != NULL && current->left != NULL)
            current = current->left;

        return current;
    }

    Node* deleteNode(Node* node, int id) {
        if (node == NULL)
            return NULL;

        if (id < node->data.id) {
            node->left = deleteNode(node->left, id);
        }
        else if (id > node->data.id) {
            node->right = deleteNode(node->right, id);
        }
        else {
            // Case 1: Leaf node
            if (node->left == NULL && node->right == NULL) {
                delete node;
                return NULL;
            }

            // Case 2: Only right child
            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            // Case 2: Only left child
            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Two children
            // Use inorder successor from right subtree.
            Node* successor = minimumNode(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data.id);
        }

        return node;
    }

    Node* searchNode(int id, int& comparisons, bool showPath) {
        Node* current = root;
        comparisons = 0;

        if (showPath)
            cout << "BST Path: ";

        while (current != NULL) {
            comparisons++;

            if (showPath)
                cout << current->data.id;

            if (id == current->data.id) {
                if (showPath)
                    cout << " -> FOUND\n";

                return current;
            }

            if (id < current->data.id) {
                if (showPath)
                    cout << " -> L -> ";

                current = current->left;
            }
            else {
                if (showPath)
                    cout << " -> R -> ";

                current = current->right;
            }
        }

        if (showPath)
            cout << "NULL -> NOT FOUND\n";

        return NULL;
    }

    void inorder(Node* node) {
        if (node == NULL)
            return;

        inorder(node->left);
        node->data.display();
        inorder(node->right);
    }

    int heightNode(Node* node) {
        if (node == NULL)
            return 0;

        int leftHeight = heightNode(node->left);
        int rightHeight = heightNode(node->right);

        if (leftHeight > rightHeight)
            return leftHeight + 1;
        else
            return rightHeight + 1;
    }

    int countNode(Node* node) {
        if (node == NULL)
            return 0;

        return countNode(node->left)
             + countNode(node->right)
             + 1;
    }

    void destroy(Node* node) {
        if (node == NULL)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    FieldBST() {
        root = NULL;
    }

    ~FieldBST() {
        destroy(root);
    }

    bool insert(Field f) {
        int comparisons;

        if (searchNode(f.id, comparisons, false) != NULL)
            return false;

        root = insertNode(root, f);
        return true;
    }

    Field* search(int id, int& comparisons, bool showPath = false) {
        Node* result = searchNode(id, comparisons, showPath);

        if (result == NULL)
            return NULL;

        return &result->data;
    }

    bool update(Field f) {
        int comparisons;
        Node* result = searchNode(f.id, comparisons, false);

        if (result == NULL)
            return false;

        result->data = f;
        return true;
    }

    bool remove(int id) {
        int comparisons;

        if (searchNode(id, comparisons, false) == NULL)
            return false;

        root = deleteNode(root, id);
        return true;
    }

    void display() {
        if (root == NULL) {
            cout << "BST is empty.\n";
            return;
        }

        cout << "\nFields in BST Inorder (sorted by Field ID):\n";
        inorder(root);
    }

    int height() {
        return heightNode(root);
    }

    int count() {
        return countNode(root);
    }
};

// ============================================================
// SIMPLE ACTIVITY HISTORY
// Supporting feature only; not a core Data Structure.
// ============================================================
class HistoryManager {
private:
    char action[MAX_HISTORY][50];
    int fieldId[MAX_HISTORY];
    char details[MAX_HISTORY][120];
    int count;

public:
    HistoryManager() {
        count = 0;

        for (int i = 0; i < MAX_HISTORY; i++) {
            action[i][0] = '\0';
            fieldId[i] = 0;
            details[i][0] = '\0';
        }
    }

    void add(const char a[], int id, const char d[]) {
        if (count == MAX_HISTORY)
            return;

        strcpy(action[count], a);
        fieldId[count] = id;
        strcpy(details[count], d);
        count++;
    }

    void display() {
        if (count == 0) {
            cout << "No history available.\n";
            return;
        }

        cout << "\n--- ACTIVITY HISTORY ---\n";

        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". " << action[i]
                 << " | Field " << fieldId[i]
                 << " | " << details[i] << endl;
        }
    }
};

// ============================================================
// MEMBER 1 DAY 1 FARMING ASSISTANT
// Only BST-based field management is connected today.
// ============================================================
class FarmingAssistant {
private:
    FieldBST bst;
    HistoryManager history;

    void setHealth(Field& f) {
        if (f.moisture < 15 || f.temperature > 40)
            strcpy(f.health, "Critical");
        else if (f.moisture < 25 || f.temperature > 35 || f.humidity > 85)
            strcpy(f.health, "Warning");
        else
            strcpy(f.health, "Healthy");
    }

    int irrigationMinutes(float moisture) {
        if (moisture < 10)
            return 30;
        if (moisture < 20)
            return 20;
        if (moisture < 25)
            return 12;
        return 0;
    }

    void loadFieldsFromFile(const char filename[]) {
        ifstream file(filename);

        if (!file) {
            cout << "Data file not found: " << filename << endl;
            return;
        }

        int fieldCount;
        file >> fieldCount;

        if (fieldCount < 0 || fieldCount > MAX_FIELDS) {
            cout << "Invalid field count in data file.\n";
            file.close();
            return;
        }

        int loaded = 0;

        for (int i = 0; i < fieldCount; i++) {
            Field f;

            file >> f.id
                 >> f.name
                 >> f.crop
                 >> f.soilType
                 >> f.area
                 >> f.moisture
                 >> f.temperature
                 >> f.humidity
                 >> f.rainfall;

            if (!file)
                break;

            setHealth(f);

            if (bst.insert(f))
                loaded++;
        }

        file.close();

        cout << "\nFields loaded into BST: " << loaded << endl;
        cout << "BST Height: " << bst.height() << endl;

        history.add("LOAD FILE", 0,
                    "Initial field records loaded into BST");
    }

    void addField() {
        Field f;

        cout << "\nEnter Field ID: ";
        cin >> f.id;

        int comparisons;

        if (bst.search(f.id, comparisons, false) != NULL) {
            cout << "Field ID already exists.\n";
            return;
        }

        cin.ignore(1000, '\n');

        cout << "Enter Field Name: ";
        cin.getline(f.name, 40);

        cout << "Enter Crop: ";
        cin.getline(f.crop, 30);

        cout << "Enter Soil Type: ";
        cin.getline(f.soilType, 30);

        cout << "Enter Area (acres): ";
        cin >> f.area;

        cout << "Enter Soil Moisture (%): ";
        cin >> f.moisture;

        cout << "Enter Temperature (C): ";
        cin >> f.temperature;

        cout << "Enter Humidity (%): ";
        cin >> f.humidity;

        cout << "Enter Rainfall (mm): ";
        cin >> f.rainfall;

        if (f.area <= 0 ||
            f.moisture < 0 || f.moisture > 100 ||
            f.humidity < 0 || f.humidity > 100) {

            cout << "Invalid field values.\n";
            return;
        }

        setHealth(f);

        if (bst.insert(f)) {
            cout << "Field inserted into BST.\n";
            history.add("ADD FIELD", f.id,
                        "Field inserted into BST");
        }
    }

    void searchField() {
        int id;
        int comparisons = 0;

        cout << "Enter Field ID: ";
        cin >> id;

        Field* result = bst.search(id, comparisons, true);

        cout << "Comparisons: " << comparisons << endl;

        if (result == NULL) {
            cout << "Field not found.\n";
            return;
        }

        result->display();
    }

    void updateField() {
        int id;
        int comparisons;

        cout << "Enter Field ID to update: ";
        cin >> id;

        Field* oldField = bst.search(id, comparisons, false);

        if (oldField == NULL) {
            cout << "Field not found.\n";
            return;
        }

        Field updated = *oldField;

        cout << "Current Record:\n";
        updated.display();

        cout << "Enter New Moisture (%): ";
        cin >> updated.moisture;

        cout << "Enter New Temperature (C): ";
        cin >> updated.temperature;

        cout << "Enter New Humidity (%): ";
        cin >> updated.humidity;

        cout << "Enter New Rainfall (mm): ";
        cin >> updated.rainfall;

        if (updated.moisture < 0 || updated.moisture > 100 ||
            updated.humidity < 0 || updated.humidity > 100) {

            cout << "Invalid values. Update cancelled.\n";
            return;
        }

        setHealth(updated);
        bst.update(updated);

        cout << "Field updated successfully.\n";
        history.add("UPDATE FIELD", id,
                    "Environmental values updated in BST");
    }

    void deleteField() {
        int id;

        cout << "Enter Field ID to delete: ";
        cin >> id;

        if (bst.remove(id)) {
            cout << "Field deleted from BST.\n";
            history.add("DELETE FIELD", id,
                        "Field removed from BST");
        }
        else {
            cout << "Field not found.\n";
        }
    }

    void showBSTStatus() {
        cout << "\n--- BST STATUS ---\n";
        cout << "Total Fields: " << bst.count() << endl;
        cout << "BST Height: " << bst.height() << endl;
    }

public:
    FarmingAssistant() {
        loadFieldsFromFile("fields_data.txt");
    }

    void run() {
        int choice;

        do {
            cout << "\n=========================================\n";
            cout << " AGRISENSE - MEMBER 1 - DAY 1\n";
            cout << " BST FIELD MANAGEMENT MODULE\n";
            cout << "=========================================\n";
            cout << "1. Add Field\n";
            cout << "2. Search Field\n";
            cout << "3. Update Field\n";
            cout << "4. Delete Field\n";
            cout << "5. Display Fields Inorder\n";
            cout << "6. BST Status\n";
            cout << "7. Activity History\n";
            cout << "0. Exit\n";
            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                addField();
                break;
            case 2:
                searchField();
                break;
            case 3:
                updateField();
                break;
            case 4:
                deleteField();
                break;
            case 5:
                bst.display();
                break;
            case 6:
                showBSTStatus();
                break;
            case 7:
                history.display();
                break;
            case 0:
                cout << "Member 1 Day 1 work complete.\n";
                break;
            default:
                cout << "Invalid choice.\n";
            }

        } while (choice != 0);
    }
};

// ============================================================
// MAIN
// ============================================================
int main() {
    FarmingAssistant assistant;
    assistant.run();
    return 0;
}
