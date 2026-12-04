#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;
const int MAX_FIELDS = 40;
const int MAX_ALERTS = 40;
const int MAX_QUEUE = 40;
const int MAX_GRAPH = 25;
const int HASH_SIZE = 10;
const int MAX_HISTORY = 80;
class Field 
{                   // BASIC FARM FIELD RECORD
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

    void display() const 
    {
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
class Alert 
{              // ALERT RECORD FOR MAX HEAP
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

class IrrigationRequest {                 // IRRIGATION REQUEST FOR CIRCULAR QUEUE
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
class FieldBST {                        // 1. BINARY SEARCH TREE - FIELD RECORDS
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
    Node* insertNode(Node* node, Field f)
    {
        if (node == NULL)
            return new Node(f);

        if (f.id < node->data.id)
            node->left = insertNode(node->left, f);
        else if (f.id > node->data.id)
            node->right = insertNode(node->right, f);

        return node;
    }

    Node* minimumNode(Node* node) 
    {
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
            // Case 1: Leaf
            if (node->left == NULL && node->right == NULL) {
                delete node;
                return NULL;
            }

            // Case 2: One child - right
            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            // Case 2: One child - left
            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Two children - inorder successor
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

        return countNode(node->left) + countNode(node->right) + 1;
    }

    void inorder(Node* node) {
        if (node == NULL)
            return;

        inorder(node->left);
        node->data.display();
        inorder(node->right);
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
class FieldAVL {                     // 2. AVL TREE - SAME FIELD RECORDS
private:
    class Node {
    public:
        Field data;
        Node* left;
        Node* right;
        int height;

        Node(Field f) {
            data = f;
            left = NULL;
            right = NULL;
            height = 1;
        }
    };

    Node* root;

    int nodeHeight(Node* node) {
        if (node == NULL)
            return 0;
        return node->height;
    }

    int maxValue(int a, int b) {
        if (a > b)
            return a;
        return b;
    }

    int balanceFactor(Node* node) {
        if (node == NULL)
            return 0;

        return nodeHeight(node->left) - nodeHeight(node->right);
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = 1 + maxValue(nodeHeight(y->left), nodeHeight(y->right));
        x->height = 1 + maxValue(nodeHeight(x->left), nodeHeight(x->right));

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        x->height = 1 + maxValue(nodeHeight(x->left), nodeHeight(x->right));
        y->height = 1 + maxValue(nodeHeight(y->left), nodeHeight(y->right));

        return y;
    }

    Node* insertNode(Node* node, Field f, bool showRotation) {
        if (node == NULL)
            return new Node(f);

        if (f.id < node->data.id)
            node->left = insertNode(node->left, f, showRotation);
        else if (f.id > node->data.id)
            node->right = insertNode(node->right, f, showRotation);
        else
            return node;

        node->height = 1 + maxValue(nodeHeight(node->left), nodeHeight(node->right));
        int bf = balanceFactor(node);

        // LL
        if (bf > 1 && f.id < node->left->data.id) {
            if (showRotation)
                cout << "AVL: LL case at " << node->data.id << " -> Right Rotation\n";
            return rightRotate(node);
        }

        // RR
        if (bf < -1 && f.id > node->right->data.id) {
            if (showRotation)
                cout << "AVL: RR case at " << node->data.id << " -> Left Rotation\n";
            return leftRotate(node);
        }

        // LR
        if (bf > 1 && f.id > node->left->data.id) {
            if (showRotation)
                cout << "AVL: LR case at " << node->data.id << "\n";
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RL
        if (bf < -1 && f.id < node->right->data.id) {
            if (showRotation)
                cout << "AVL: RL case at " << node->data.id << "\n";
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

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
            if (node->left == NULL && node->right == NULL) {
                delete node;
                return NULL;
            }
            else if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            else {
                Node* successor = minimumNode(node->right);
                node->data = successor->data;
                node->right = deleteNode(node->right, successor->data.id);
            }
        }

        node->height = 1 + maxValue(nodeHeight(node->left), nodeHeight(node->right));
        int bf = balanceFactor(node);

        // LL after deletion
        if (bf > 1 && balanceFactor(node->left) >= 0)
            return rightRotate(node);

        // LR after deletion
        if (bf > 1 && balanceFactor(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RR after deletion
        if (bf < -1 && balanceFactor(node->right) <= 0)
            return leftRotate(node);

        // RL after deletion
        if (bf < -1 && balanceFactor(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node* searchNode(int id, int& comparisons, bool showPath) {
        Node* current = root;
        comparisons = 0;

        if (showPath)
            cout << "AVL Path: ";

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

    void destroy(Node* node) {
        if (node == NULL)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    FieldAVL() {
        root = NULL;
    }

    ~FieldAVL() {
        destroy(root);
    }

    bool insert(Field f, bool showRotation = true) {
        int comparisons;

        if (searchNode(f.id, comparisons, false) != NULL)
            return false;

        root = insertNode(root, f, showRotation);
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
            cout << "AVL is empty.\n";
            return;
        }

        cout << "\nFields in AVL Inorder:\n";
        inorder(root);
    }

    int height() {
        return nodeHeight(root);
    }
};

class MaxHeap {                // 3. MAX HEAP - PRIORITY FARM ALERTS
private:
    Alert heap[MAX_ALERTS];
    int size;

    void swapAlert(int a, int b) {
        Alert temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

public:
    MaxHeap() {
        size = 0;
    }

    bool isEmpty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }

    void insert(int fieldId, int priority, const char message[]) {
        if (size == MAX_ALERTS) {
            cout << "Alert heap is full.\n";
            return;
        }

        int i = size;
        heap[i].fieldId = fieldId;
        heap[i].priority = priority;
        strcpy(heap[i].message, message);
        size++;

        // Heapify upward
        while (i > 0) {
            int parent = (i - 1) / 2;

            if (heap[parent].priority >= heap[i].priority)
                break;

            swapAlert(parent, i);
            i = parent;
        }

        cout << "Alert inserted into Max Heap.\n";
    }

    void showHighestPriority() {
        if (isEmpty()) {
            cout << "No alerts available.\n";
            return;
        }

        cout << "Highest Priority Alert -> Field " << heap[0].fieldId
            << " | Priority " << heap[0].priority
            << " | " << heap[0].message << endl;
    }

    void removeHighestPriority() {
        if (isEmpty()) {
            cout << "No alerts to handle.\n";
            return;
        }

        cout << "Handled Alert -> Field " << heap[0].fieldId
            << " | " << heap[0].message << endl;

        heap[0] = heap[size - 1];
        size--;

        // Heapify downward
        int i = 0;

        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < size && heap[left].priority > heap[largest].priority)
                largest = left;

            if (right < size && heap[right].priority > heap[largest].priority)
                largest = right;

            if (largest == i)
                break;

            swapAlert(i, largest);
            i = largest;
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "No alerts available.\n";
            return;
        }

        cout << "\n--- MAX HEAP ARRAY ---\n";
        for (int i = 0; i < size; i++) {
            cout << "Index " << i
                << " | Field " << heap[i].fieldId
                << " | Priority " << heap[i].priority
                << " | " << heap[i].message << endl;
        }

        cout << "\nHeap Index Relations:\n";
        for (int i = 0; i < size; i++) {
            cout << "Index " << i;
            if (i > 0)
                cout << " | Parent=" << (i - 1) / 2;

            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size)
                cout << " | Left=" << left;
            if (right < size)
                cout << " | Right=" << right;

            cout << endl;
        }
    }
};

class IrrigationQueue {                          // 4. CIRCULAR QUEUE - IRRIGATION REQUESTS
private:
    IrrigationRequest requests[MAX_QUEUE];
    int front;
    int rear;
    int count;

public:
    IrrigationQueue() {
        front = 0;
        rear = 0;
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == MAX_QUEUE;
    }

    int getCount() {
        return count;
    }

    bool containsField(int fieldId) {
        for (int i = 0; i < count; i++) {
            int index = (front + i) % MAX_QUEUE;
            if (requests[index].fieldId == fieldId)
                return true;
        }

        return false;
    }

    void enqueue(int fieldId, const char fieldName[], int minutes) {
        if (isFull()) {
            cout << "Irrigation queue is full.\n";
            return;
        }

        if (containsField(fieldId)) {
            cout << "Field is already waiting in irrigation queue.\n";
            return;
        }

        requests[rear].fieldId = fieldId;
        strcpy(requests[rear].fieldName, fieldName);
        requests[rear].minutes = minutes;

        rear = (rear + 1) % MAX_QUEUE;
        count++;

        cout << "Irrigation request added at REAR.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "No pending irrigation requests.\n";
            return;
        }

        cout << "Processing FRONT request -> Field "
            << requests[front].fieldId
            << " (" << requests[front].fieldName << ")"
            << " for " << requests[front].minutes << " minutes.\n";

        front = (front + 1) % MAX_QUEUE;
        count--;
    }

    void display() {
        if (isEmpty()) {
            cout << "Irrigation queue is empty.\n";
            return;
        }

        cout << "\nFRONT -> ";

        for (int i = 0; i < count; i++) {
            int index = (front + i) % MAX_QUEUE;

            cout << "[Field " << requests[index].fieldId
                << ", " << requests[index].minutes << " min]";

            if (i != count - 1)
                cout << " -> ";
        }

        cout << " <- REAR\n";
        cout << "front index = " << front
            << " | rear index = " << rear
            << " | size = " << count << endl;
    }

    int totalMinutes() {
        int total = 0;

        for (int i = 0; i < count; i++) {
            int index = (front + i) % MAX_QUEUE;
            total += requests[index].minutes;
        }

        return total;
    }
};

class HashTable {                  // 5. HASH TABLE - SYMPTOM BASED DISEASE LOOKUP
private:
    class Node {
    public:
        char symptom[30];
        char disease[60];
        char advice[140];
        Node* next;

        Node(const char s[], const char d[], const char a[]) {
            strcpy(symptom, s);
            strcpy(disease, d);
            strcpy(advice, a);
            next = NULL;
        }
    };

    Node* table[HASH_SIZE];

    int hashFunction(const char key[]) {
        int sum = 0;

        for (int i = 0; key[i] != '\0'; i++)
            sum += key[i];

        return sum % HASH_SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < HASH_SIZE; i++)
            table[i] = NULL;

        insert("yellowing", "Possible nutrient deficiency",
            "Check soil nutrients and crop water condition.");
        insert("brownspots", "Possible leaf spot disease",
            "Inspect affected leaves and confirm with crop-specific guidance.");
        insert("wilting", "Possible water stress or root problem",
            "Check soil moisture and inspect roots.");
        insert("whitepatches", "Possible powdery mildew",
            "Improve airflow and confirm disease before treatment.");
        insert("stuntedgrowth", "Possible nutrient or root issue",
            "Check nutrients, soil condition and crop growth stage.");
    }

    ~HashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            Node* current = table[i];

            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insert(const char symptom[], const char disease[], const char advice[]) {
        int index = hashFunction(symptom);
        Node* current = table[index];

        // Update existing key if present
        while (current != NULL) {
            if (strcmp(current->symptom, symptom) == 0) {
                strcpy(current->disease, disease);
                strcpy(current->advice, advice);
                return;
            }
            current = current->next;
        }

        Node* newNode = new Node(symptom, disease, advice);
        newNode->next = table[index];
        table[index] = newNode;
    }

    bool search(const char symptom[], bool showBucket = true) {
        int index = hashFunction(symptom);

        if (showBucket)
            cout << "Hash index = " << index << endl;

        Node* current = table[index];
        int chainPosition = 1;

        while (current != NULL) {
            if (strcmp(current->symptom, symptom) == 0) {
                cout << "Found at chain position " << chainPosition << endl;
                cout << "Possible match: " << current->disease << endl;
                cout << "Guidance: " << current->advice << endl;
                cout << "Note: This is not a confirmed diagnosis.\n";
                return true;
            }

            current = current->next;
            chainPosition++;
        }

        cout << "No matching symptom found.\n";
        return false;
    }

    void display() {
        cout << "\n--- HASH TABLE WITH SEPARATE CHAINING ---\n";

        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "Bucket " << i << ": ";
            Node* current = table[i];

            if (current == NULL) {
                cout << "EMPTY";
            }
            else {
                while (current != NULL) {
                    cout << current->symptom;
                    if (current->next != NULL)
                        cout << " -> ";
                    current = current->next;
                }
            }

            cout << endl;
        }
    }
};
class FarmGraph {                            // 6. GRAPH + BFS - WATER ROUTING BETWEEN RESERVOIR AND FIELDS
private:
    int ids[MAX_GRAPH];
    char names[MAX_GRAPH][40];
    bool active[MAX_GRAPH];
    int adj[MAX_GRAPH][MAX_GRAPH];
    int vertexCount;

    int findIndex(int id) {
        for (int i = 0; i < vertexCount; i++) {
            if (active[i] && ids[i] == id)
                return i;
        }

        return -1;
    }

public:
    FarmGraph() {
        vertexCount = 0;

        for (int i = 0; i < MAX_GRAPH; i++) {
            ids[i] = -1;
            strcpy(names[i], "");
            active[i] = false;

            for (int j = 0; j < MAX_GRAPH; j++)
                adj[i][j] = 0;
        }

        // Reservoir is the first graph vertex
        addLocation(0, "Main Reservoir");
    }

    bool addLocation(int id, const char name[]) {
        if (findIndex(id) != -1)
            return false;

        if (vertexCount == MAX_GRAPH) {
            cout << "Graph is full.\n";
            return false;
        }

        ids[vertexCount] = id;
        strcpy(names[vertexCount], name);
        active[vertexCount] = true;
        vertexCount++;
        return true;
    }

    bool removeLocation(int id) {
        int index = findIndex(id);

        if (index == -1)
            return false;

        active[index] = false;

        for (int i = 0; i < vertexCount; i++) {
            adj[index][i] = 0;
            adj[i][index] = 0;
        }

        return true;
    }

    void addEdge(int id1, int id2, bool showMessage = true) {
        int a = findIndex(id1);
        int b = findIndex(id2);

        if (a == -1 || b == -1) {
            if (showMessage)
                cout << "Both graph locations must exist first.\n";
            return;
        }

        adj[a][b] = 1;
        adj[b][a] = 1;

        if (showMessage)
            cout << "Connection added.\n";
    }

    void blockEdge(int id1, int id2) {
        int a = findIndex(id1);
        int b = findIndex(id2);

        if (a == -1 || b == -1) {
            cout << "Location not found.\n";
            return;
        }

        adj[a][b] = 0;
        adj[b][a] = 0;
        cout << "Connection blocked/removed.\n";
    }

    void display() {
        cout << "\n--- FARM WATER NETWORK GRAPH ---\n";

        for (int i = 0; i < vertexCount; i++) {
            if (!active[i])
                continue;

            cout << ids[i] << " (" << names[i] << ") -> ";
            bool found = false;

            for (int j = 0; j < vertexCount; j++) {
                if (active[j] && adj[i][j] == 1) {
                    cout << ids[j] << " ";
                    found = true;
                }
            }

            if (!found)
                cout << "No connections";

            cout << endl;
        }
    }

    bool bfsShortestRoute(int sourceId, int destinationId) {
        int source = findIndex(sourceId);
        int destination = findIndex(destinationId);

        if (source == -1 || destination == -1) {
            cout << "Source or destination not found in graph.\n";
            return false;
        }

        bool visited[MAX_GRAPH];
        int parent[MAX_GRAPH];
        int queue[MAX_GRAPH];
        int qFront = 0;
        int qRear = 0;

        for (int i = 0; i < MAX_GRAPH; i++) {
            visited[i] = false;
            parent[i] = -1;
        }

        visited[source] = true;
        queue[qRear++] = source;

        cout << "BFS Visit Order: ";

        while (qFront < qRear) {
            int current = queue[qFront++];
            cout << ids[current] << " ";

            if (current == destination)
                break;

            for (int i = 0; i < vertexCount; i++) {
                if (active[i] && adj[current][i] == 1 && !visited[i]) {
                    visited[i] = true;
                    parent[i] = current;
                    queue[qRear++] = i;
                }
            }
        }

        cout << endl;

        if (!visited[destination]) {
            cout << "No water route available.\n";
            return false;
        }

        int path[MAX_GRAPH];
        int pathSize = 0;
        int current = destination;

        while (current != -1) {
            path[pathSize++] = current;
            current = parent[current];
        }

        cout << "Shortest Hop Route: ";

        for (int i = pathSize - 1; i >= 0; i--) {
            cout << names[path[i]] << "(" << ids[path[i]] << ")";

            if (i != 0)
                cout << " -> ";
        }

        cout << "\nTotal Hops: " << pathSize - 1 << endl;
        return true;
    }
};
class HistoryManager {                  // SIMPLE HISTORY ARRAY
private:
    char action[MAX_HISTORY][50];
    int fieldId[MAX_HISTORY];
    char details[MAX_HISTORY][120];
    int count;

public:
    HistoryManager() {
        count = 0;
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
class FarmingAssistant {
private:                                          // MAIN FARMING ASSISTANT
    FieldBST bst;
    FieldAVL avl;
    MaxHeap alertHeap;
    IrrigationQueue irrigationQueue;
    HashTable diseaseTable;
    FarmGraph farmGraph;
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

    void loadDataFromFile(const char filename[]) {           // LOAD INITIAL PROJECT DATA FROM TEXT FILE
        ifstream file(filename);

        if (!file) {
            cout << "Data file not found: " << filename << endl;
            cout << "Place the text file in the same folder as the program.\n";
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

            if (!file) {
                cout << "Error while reading field record " << i + 1 << ".\n";
                break;
            }

            setHealth(f);

            bool bstInserted = bst.insert(f);
            bool avlInserted = avl.insert(f, false);

            if (bstInserted && avlInserted) {
                farmGraph.addLocation(f.id, f.name);
                loaded++;
            }
        }

        int edgeCount = 0;

        if (file >> edgeCount) {
            for (int i = 0; i < edgeCount; i++) {
                int fromId, toId;
                file >> fromId >> toId;

                if (!file)
                    break;

                farmGraph.addEdge(fromId, toId, false);
            }
        }

        file.close();

        cout << "\nAgriSense startup data loaded from " << filename << ".\n";
        cout << "Fields loaded: " << loaded << endl;
        cout << "BST Height: " << bst.height()
            << " | AVL Height: " << avl.height() << endl;

        history.add("LOAD FILE", 0, "Initial field and graph data loaded from text file");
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

        cout << "Enter Crop (Wheat/Rice/Cotton/Maize): ";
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

        if (f.area <= 0 || f.moisture < 0 || f.moisture > 100 ||
            f.humidity < 0 || f.humidity > 100) {
            cout << "Invalid field values. Field was not added.\n";
            return;
        }

        setHealth(f);

        bst.insert(f);
        cout << "Inserted into BST.\n";

        avl.insert(f, true);
        cout << "Inserted into AVL.\n";

        farmGraph.addLocation(f.id, f.name);

        cout << "Field added to graph. Use Graph menu to connect it to Reservoir(0) or other fields.\n";
        history.add("ADD FIELD", f.id, "Inserted into BST, AVL and Graph");
    }

    void searchField() {
        int id;
        cout << "Enter Field ID: ";
        cin >> id;

        int bstComparisons = 0;
        int avlComparisons = 0;

        cout << "\n--- BST SEARCH ---\n";
        Field* bstField = bst.search(id, bstComparisons, true);
        cout << "BST Comparisons: " << bstComparisons << endl;

        cout << "\n--- AVL SEARCH ---\n";
        Field* avlField = avl.search(id, avlComparisons, true);
        cout << "AVL Comparisons: " << avlComparisons << endl;

        if (bstField == NULL || avlField == NULL) {
            cout << "Field not found.\n";
            return;
        }

        cout << "\nField Record:\n";
        bstField->display();
    }

    void updateField() {
        int id;
        cout << "Enter Field ID to update: ";
        cin >> id;

        int comparisons;
        Field* oldField = bst.search(id, comparisons, false);

        if (oldField == NULL) {
            cout << "Field not found.\n";
            return;
        }

        Field updated = *oldField;

        cout << "Current record:\n";
        updated.display();

        cout << "\nEnter new Moisture (%): ";
        cin >> updated.moisture;

        cout << "Enter new Temperature (C): ";
        cin >> updated.temperature;

        cout << "Enter new Humidity (%): ";
        cin >> updated.humidity;

        cout << "Enter new Rainfall (mm): ";
        cin >> updated.rainfall;

        if (updated.moisture < 0 || updated.moisture > 100 ||
            updated.humidity < 0 || updated.humidity > 100) {
            cout << "Invalid values. Update cancelled.\n";
            return;
        }

        setHealth(updated);
        bst.update(updated);
        avl.update(updated);

        cout << "Field updated in BOTH BST and AVL.\n";
        history.add("UPDATE FIELD", id, "Environmental values updated in BST and AVL");
    }

    void deleteField() {
        int id;
        cout << "Enter Field ID to delete: ";
        cin >> id;

        int comparisons;
        Field* f = bst.search(id, comparisons, false);

        if (f == NULL) {
            cout << "Field not found.\n";
            return;
        }

        bst.remove(id);
        avl.remove(id);
        farmGraph.removeLocation(id);

        cout << "Field deleted from BST, AVL and Graph.\n";
        history.add("DELETE FIELD", id, "Removed from BST, AVL and Graph");
    }

    void displayFields() {
        cout << "\n1. Display BST Inorder\n";
        cout << "2. Display AVL Inorder\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (choice == 1)
            bst.display();
        else if (choice == 2)
            avl.display();
        else
            cout << "Invalid choice.\n";
    }

    void compareBSTAVL() {
        cout << "\n--- BST VS AVL PERFORMANCE ---\n";
        cout << "Total Field Records: " << bst.count() << endl;
        cout << "BST Height: " << bst.height() << endl;
        cout << "AVL Height: " << avl.height() << endl;

        int id;
        cout << "\nEnter Field ID for search comparison: ";
        cin >> id;

        int bstComparisons = 0;
        int avlComparisons = 0;

        bst.search(id, bstComparisons, true);
        avl.search(id, avlComparisons, true);

        cout << "\nBST comparisons = " << bstComparisons << endl;
        cout << "AVL comparisons = " << avlComparisons << endl;
        cout << "BST can become skewed; AVL maintains balance using rotations.\n";
    }

    void cropRecommendation() {
        float n, p, k, ph, temperature, humidity, rainfall;

        cout << "\nEnter Nitrogen (N): ";
        cin >> n;
        cout << "Enter Phosphorus (P): ";
        cin >> p;
        cout << "Enter Potassium (K): ";
        cin >> k;
        cout << "Enter Soil pH: ";
        cin >> ph;
        cout << "Enter Temperature (C): ";
        cin >> temperature;
        cout << "Enter Humidity (%): ";
        cin >> humidity;
        cout << "Enter Rainfall (mm): ";
        cin >> rainfall;

        cout << "\nRule-Based Crop Suggestions:\n";
        bool suggested = false;

        if (rainfall > 150 && humidity > 60 && n >= 40) {
            cout << "- Rice\n";
            suggested = true;
        }

        if (rainfall >= 40 && rainfall <= 150 &&
            temperature >= 10 && temperature <= 30 &&
            ph >= 6.0 && ph <= 8.0) {
            cout << "- Wheat\n";
            suggested = true;
        }

        if (temperature >= 20 && temperature <= 35 &&
            rainfall >= 40 && p >= 20) {
            cout << "- Maize\n";
            suggested = true;
        }

        if (temperature >= 20 && temperature <= 40 &&
            rainfall < 100 && k >= 20) {
            cout << "- Cotton\n";
            suggested = true;
        }

        if (!suggested)
            cout << "- No strong match. Review conditions.\n";

        cout << "Transparent rules are used; no external ML library is required.\n";
        history.add("CROP RECOMMENDATION", 0, "Rule-based crop analysis performed");
    }

    void diseaseDiagnosis() {
        char symptom[30];

        cout << "\nAvailable symptom keys:\n";
        cout << "yellowing | brownspots | wilting | whitepatches | stuntedgrowth\n";
        cout << "Enter symptom: ";
        cin >> symptom;

        diseaseTable.search(symptom, true);
        history.add("DISEASE LOOKUP", 0, "Hash table symptom search performed");
    }

    void fertilizerRecommendation() {
        float n, p, k;

        cout << "\nEnter Soil N: ";
        cin >> n;
        cout << "Enter Soil P: ";
        cin >> p;
        cout << "Enter Soil K: ";
        cin >> k;

        cout << "\nFertilizer Guidance:\n";
        bool low = false;

        if (n < 40) {
            cout << "- Nitrogen appears low. Consider nitrogen-focused guidance.\n";
            low = true;
        }
        if (p < 20) {
            cout << "- Phosphorus appears low. Consider phosphorus-focused guidance.\n";
            low = true;
        }
        if (k < 20) {
            cout << "- Potassium appears low. Consider potassium-focused guidance.\n";
            low = true;
        }
        if (!low)
            cout << "- No obvious low NPK value using project thresholds.\n";

        cout << "Confirm important fertilizer decisions with local soil guidance.\n";
    }

    void smartIrrigation() {
        int id;
        cout << "Enter Field ID: ";
        cin >> id;

        int comparisons;
        Field* field = bst.search(id, comparisons, false);

        if (field == NULL) {
            cout << "Field not found.\n";
            return;
        }

        int minutes = irrigationMinutes(field->moisture);

        if (field->rainfall >= 10) {
            cout << "Rainfall is sufficient/high; postpone irrigation and reassess.\n";
            return;
        }

        if (minutes == 0) {
            cout << "Immediate irrigation is not required by current project rules.\n";
            return;
        }

        irrigationQueue.enqueue(field->id, field->name, minutes);
        cout << "Recommended irrigation time: " << minutes << " minutes.\n";
        history.add("IRRIGATION REQUEST", id, "Added to circular queue");
    }

    void weatherBasedFarming() {
        float temperature, humidity, rain;

        cout << "\nEnter Current Temperature (C): ";
        cin >> temperature;
        cout << "Enter Humidity (%): ";
        cin >> humidity;
        cout << "Enter Forecast Rainfall (mm): ";
        cin >> rain;

        cout << "\nWeather-Based Guidance:\n";

        if (rain >= 10)
            cout << "- Rain expected: review or delay irrigation.\n";
        if (temperature > 35)
            cout << "- Hot conditions: monitor heat and water stress.\n";
        if (humidity > 80)
            cout << "- High humidity: monitor fungal disease conditions.\n";
        if (rain < 2 && temperature > 30)
            cout << "- Hot and dry: check soil moisture frequently.\n";
        if (rain < 10 && temperature <= 35 && humidity <= 80)
            cout << "- Conditions are generally manageable.\n";

        cout << "Weather is manually entered; no external API is used.\n";
    }

    void yieldPrediction() {
        int id;
        cout << "Enter Field ID: ";
        cin >> id;

        int comparisons;
        Field* field = bst.search(id, comparisons, false);

        if (field == NULL) {
            cout << "Field not found.\n";
            return;
        }

        float rate;

        if (strcmp(field->crop, "Wheat") == 0)
            rate = 1.2;
        else if (strcmp(field->crop, "Rice") == 0)
            rate = 1.5;
        else if (strcmp(field->crop, "Cotton") == 0)
            rate = 0.8;
        else if (strcmp(field->crop, "Maize") == 0)
            rate = 1.4;
        else {
            cout << "Yield reference is not available for this crop.\n";
            return;
        }

        float conditionFactor = 1.0;

        if (field->moisture < 20)
            conditionFactor -= 0.20;
        if (field->temperature > 38)
            conditionFactor -= 0.15;
        if (field->rainfall >= 20 && field->rainfall <= 120)
            conditionFactor += 0.10;

        if (conditionFactor < 0.5)
            conditionFactor = 0.5;
        if (conditionFactor > 1.2)
            conditionFactor = 1.2;

        float expectedYield = field->area * rate * conditionFactor;

        cout << "Crop: " << field->crop << endl;
        cout << "Reference Yield/Acre: " << rate << " tons\n";
        cout << "Condition Factor: " << conditionFactor << endl;
        cout << "Estimated Total Production: " << expectedYield << " tons\n";
        cout << "This is a transparent project estimate, not a trained ML model.\n";
    }

    void alertCenter() {
        int choice;

        cout << "\n1. Add Manual Alert\n";
        cout << "2. Show Highest Priority Alert\n";
        cout << "3. Handle Highest Priority Alert\n";
        cout << "4. Display Complete Heap\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            int fieldId, priority;
            char message[100];

            cout << "Field ID (0 for general alert): ";
            cin >> fieldId;
            cout << "Priority (1-10): ";
            cin >> priority;

            if (priority < 1 || priority > 10) {
                cout << "Invalid priority.\n";
                return;
            }

            cin.ignore(1000, '\n');
            cout << "Alert Message: ";
            cin.getline(message, 100);

            alertHeap.insert(fieldId, priority, message);
        }
        else if (choice == 2) {
            alertHeap.showHighestPriority();
        }
        else if (choice == 3) {
            alertHeap.removeHighestPriority();
        }
        else if (choice == 4) {
            alertHeap.display();
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    void irrigationMenu() {
        int choice;

        cout << "\n1. Display Irrigation Queue\n";
        cout << "2. Process Next Request\n";
        cout << "3. Show Estimated Total Queue Time\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
            irrigationQueue.display();
        else if (choice == 2)
            irrigationQueue.dequeue();
        else if (choice == 3)
            cout << "Total queued irrigation time: " << irrigationQueue.totalMinutes() << " minutes.\n";
        else
            cout << "Invalid choice.\n";
    }

    void hashMenu() {
        int choice;

        cout << "\n1. Search Symptom\n";
        cout << "2. Display Hash Table\n";
        cout << "3. Add / Update Symptom Record\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            diseaseDiagnosis();
        }
        else if (choice == 2) {
            diseaseTable.display();
        }
        else if (choice == 3) {
            char symptom[30];
            char disease[60];
            char advice[140];

            cout << "Symptom key (no spaces): ";
            cin >> symptom;
            cin.ignore(1000, '\n');

            cout << "Disease / possible cause: ";
            cin.getline(disease, 60);

            cout << "Advice: ";
            cin.getline(advice, 140);

            diseaseTable.insert(symptom, disease, advice);
            cout << "Hash record added/updated.\n";
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    void graphMenu() {
        int choice;

        cout << "\n1. Display Water Network\n";
        cout << "2. Add Connection\n";
        cout << "3. Block Connection\n";
        cout << "4. BFS Shortest Route\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            farmGraph.display();
        }
        else if (choice == 2) {
            int a, b;
            cout << "First Location ID (Reservoir=0): ";
            cin >> a;
            cout << "Second Location ID: ";
            cin >> b;
            farmGraph.addEdge(a, b);
        }
        else if (choice == 3) {
            int a, b;
            cout << "First Location ID: ";
            cin >> a;
            cout << "Second Location ID: ";
            cin >> b;
            farmGraph.blockEdge(a, b);
        }
        else if (choice == 4) {
            int source, destination;
            cout << "Source ID (Reservoir=0): ";
            cin >> source;
            cout << "Destination ID: ";
            cin >> destination;
            farmGraph.bfsShortestRoute(source, destination);
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    void integratedSmartAnalysis() {
        int id;
        cout << "Enter Field ID for complete DS analysis: ";
        cin >> id;

        int bstComparisons = 0;
        int avlComparisons = 0;

        cout << "\n====================================================\n";
        cout << "INTEGRATED DATA STRUCTURES FLOW\n";
        cout << "BST -> AVL -> HASH -> HEAP -> QUEUE -> GRAPH/BFS\n";
        cout << "====================================================\n";

        cout << "\n[1] BST FIELD SEARCH\n";
        Field* field = bst.search(id, bstComparisons, true);
        cout << "BST comparisons: " << bstComparisons << endl;

        if (field == NULL) {
            cout << "Field not found. Analysis stopped.\n";
            return;
        }

        cout << "\n[2] AVL BALANCED INDEX CHECK\n";
        avl.search(id, avlComparisons, true);
        cout << "AVL comparisons: " << avlComparisons << endl;

        cout << "\n[3] HASH TABLE DISEASE LOOKUP\n";
        char symptom[30];
        cout << "Enter symptom key or type none: ";
        cin >> symptom;

        if (strcmp(symptom, "none") != 0)
            diseaseTable.search(symptom, true);
        else
            cout << "No symptom lookup requested.\n";

        cout << "\n[4] SMART FIELD CONDITION ANALYSIS\n";
        field->display();

        bool alertCreated = false;
        int priority = 0;
        char message[100];
        strcpy(message, "");

        if (field->moisture < 15) {
            priority = 10;
            strcpy(message, "Critical low soil moisture");
            alertCreated = true;
        }
        else if (field->temperature > 40) {
            priority = 9;
            strcpy(message, "Extreme temperature stress");
            alertCreated = true;
        }
        else if (field->humidity > 85) {
            priority = 7;
            strcpy(message, "High humidity disease risk");
            alertCreated = true;
        }
        else if (field->moisture < 25) {
            priority = 6;
            strcpy(message, "Low soil moisture warning");
            alertCreated = true;
        }

        if (alertCreated) {
            cout << "Problem detected: " << message << endl;

            cout << "\n[5] MAX HEAP ALERT INSERTION\n";
            alertHeap.insert(field->id, priority, message);
            alertHeap.showHighestPriority();
        }
        else {
            cout << "No critical alert is required.\n";
        }

        cout << "\n[6] CIRCULAR IRRIGATION QUEUE\n";
        int minutes = irrigationMinutes(field->moisture);

        if (minutes > 0 && field->rainfall < 10) {
            irrigationQueue.enqueue(field->id, field->name, minutes);
            irrigationQueue.display();
        }
        else {
            cout << "No irrigation request added.\n";
        }

        cout << "\n[7] GRAPH + BFS WATER ROUTE\n";
        farmGraph.bfsShortestRoute(0, field->id);

        cout << "\n[8] BST VS AVL SUMMARY\n";
        cout << "BST Height: " << bst.height()
            << " | AVL Height: " << avl.height() << endl;
        cout << "BST Search Comparisons: " << bstComparisons
            << " | AVL Search Comparisons: " << avlComparisons << endl;

        history.add("SMART ANALYSIS", id,
            "BST -> AVL -> Hash -> Heap -> Queue -> Graph/BFS flow executed");

        cout << "\nIntegrated analysis completed.\n";
    }

    void dsDashboard() {
        cout << "\n====================================================\n";
        cout << "          DATA STRUCTURES STATUS DASHBOARD\n";
        cout << "====================================================\n";
        cout << "Field Records: " << bst.count() << endl;
        cout << "BST Height: " << bst.height() << endl;
        cout << "AVL Height: " << avl.height() << endl;
        cout << "Active Heap Alerts: " << alertHeap.getSize() << endl;
        cout << "Pending Irrigation Requests: " << irrigationQueue.getCount() << endl;
        cout << "Irrigation Queue Total Time: " << irrigationQueue.totalMinutes() << " min\n";
        cout << "\nComplexity Reminder:\n";
        cout << "BST Search/Insert: O(h)\n";
        cout << "AVL Search/Insert: O(log n) when balanced\n";
        cout << "Max Heap Insert/Delete: O(log n)\n";
        cout << "Circular Queue Enqueue/Dequeue: O(1)\n";
        cout << "Hash Search: Average O(1), Worst O(n) with collisions\n";
        cout << "BFS: O(V + E)\n";
    }

public:
    FarmingAssistant() {
        // Load the 15 project fields and graph connections at startup.
        loadDataFromFile("fields_data.txt");

        // One general sample alert shows heap functionality immediately.
        alertHeap.insert(0, 4, "General farm inspection reminder");
    }

    void run() {
        int choice;

        do {
            cout << "\n====================================================\n";
            cout << "              AGRISENSE \n";
            cout << "            FARMING ASSISTANT\n";
            cout << "====================================================\n";
            cout << "1.  Add Field (BST + AVL + Graph)\n";
            cout << "2.  Search Field + BST/AVL Comparison\n";
            cout << "3.  Update Field in BST + AVL\n";
            cout << "4.  Delete Field from BST + AVL + Graph\n";
            cout << "5.  Display Field Records\n";
            cout << "6.  BST vs AVL Performance Lab\n";
            cout << "7.  Crop Recommendation\n";
            cout << "8.  Plant Disease Diagnosis (Hash Table)\n";
            cout << "9.  Fertilizer Recommendation\n";
            cout << "10. Smart Irrigation Analysis\n";
            cout << "11. Weather-Based Farming Guidance\n";
            cout << "12. Crop Yield Estimate\n";
            cout << "13. Priority Alert Center (Max Heap)\n";
            cout << "14. Irrigation Manager (Circular Queue)\n";
            cout << "15. Disease Knowledge Base (Hash Table)\n";
            cout << "16. Farm Water Network (Graph + BFS)\n";
            cout << "17. Integrated Smart Analysis - ALL 6 DS\n";
            cout << "18. Data Structures Status Dashboard\n";
            cout << "19. Activity History\n";
            cout << "0.  Exit\n";
            cout << "Enter choice: ";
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
                displayFields();
                break;
            case 6:
                compareBSTAVL();
                break;
            case 7:
                cropRecommendation();
                break;
            case 8:
                diseaseDiagnosis();
                break;
            case 9:
                fertilizerRecommendation();
                break;
            case 10:
                smartIrrigation();
                break;
            case 11:
                weatherBasedFarming();
                break;
            case 12:
                yieldPrediction();
                break;
            case 13:
                alertCenter();
                break;
            case 14:
                irrigationMenu();
                break;
            case 15:
                hashMenu();
                break;
            case 16:
                graphMenu();
                break;
            case 17:
                integratedSmartAnalysis();
                break;
            case 18:
                dsDashboard();
                break;
            case 19:
                history.display();
                break;
            case 0:
                cout << "Thank you for using AgriSense!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
            }

        } while (choice != 0);
    }
};
int main() {
    FarmingAssistant assistant;
    assistant.run();
    return 0;
}
