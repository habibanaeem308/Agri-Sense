#include <iostream>
#include <cstring>
using namespace std;

// ===========================================================
// MAX HEAP + CIRCULAR QUEUE + HASH TABLE
// ============================================================

const int MAX_ALERTS = 40;
const int MAX_QUEUE = 40;
const int HASH_SIZE = 10;

// ------------------------------------------------------------
// ALERT RECORD
// ------------------------------------------------------------
class Alert
{
public:
    int fieldId;
    int priority;
    char message[100];

    Alert()
    {
        fieldId = 0;
        priority = 0;
        strcpy(message, "");
    }
};

// ------------------------------------------------------------
// IRRIGATION REQUEST RECORD
// ------------------------------------------------------------
class IrrigationRequest
{
public:
    int fieldId;
    char fieldName[40];
    int minutes;

    IrrigationRequest()
    {
        fieldId = 0;
        strcpy(fieldName, "");
        minutes = 0;
    }
};

// ============================================================
// 1. MAX HEAP - PRIORITY FARM ALERTS
// Higher priority number comes first
// ============================================================

class MaxHeap
{
private:
    Alert heap[MAX_ALERTS];
    int size;

    void swapAlert(int a, int b)
    {
        Alert temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

public:
    MaxHeap()
    {
        size = 0;
    }

    bool isEmpty()
    {
        return size == 0;
    }

    int getSize()
    {
        return size;
    }

    void insert(int fieldId, int priority, const char message[])
    {
        if (size == MAX_ALERTS)
        {
            cout << "Alert heap is full.\n";
            return;
        }

        int i = size;

        heap[i].fieldId = fieldId;
        heap[i].priority = priority;
        strcpy(heap[i].message, message);

        size++;

        // Heapify upward
        while (i > 0)
        {
            int parent = (i - 1) / 2;

            if (heap[parent].priority >= heap[i].priority)
                break;

            swapAlert(parent, i);
            i = parent;
        }

        cout << "Alert inserted into Max Heap.\n";
    }

    void showHighestPriority()
    {
        if (isEmpty())
        {
            cout << "No alerts available.\n";
            return;
        }

        cout << "Highest Priority Alert -> Field "
             << heap[0].fieldId
             << " | Priority "
             << heap[0].priority
             << " | "
             << heap[0].message
             << endl;
    }

    void removeHighestPriority()
    {
        if (isEmpty())
        {
            cout << "No alerts to handle.\n";
            return;
        }

        cout << "Handled Alert -> Field "
             << heap[0].fieldId
             << " | "
             << heap[0].message
             << endl;

        heap[0] = heap[size - 1];
        size--;

        // Heapify downward
        int i = 0;

        while (true)
        {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < size &&
                heap[left].priority > heap[largest].priority)
            {
                largest = left;
            }

            if (right < size &&
                heap[right].priority > heap[largest].priority)
            {
                largest = right;
            }

            if (largest == i)
                break;

            swapAlert(i, largest);
            i = largest;
        }
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "No alerts available.\n";
            return;
        }

        cout << "\n--- MAX HEAP ARRAY ---\n";

        for (int i = 0; i < size; i++)
        {
            cout << "Index " << i
                 << " | Field " << heap[i].fieldId
                 << " | Priority " << heap[i].priority
                 << " | " << heap[i].message
                 << endl;
        }

        cout << "\nHeap Index Relations:\n";

        for (int i = 0; i < size; i++)
        {
            cout << "Index " << i;

            if (i > 0)
                cout << " | Parent = " << (i - 1) / 2;

            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size)
                cout << " | Left = " << left;

            if (right < size)
                cout << " | Right = " << right;

            cout << endl;
        }
    }
};

// ============================================================
// 2. CIRCULAR QUEUE - IRRIGATION REQUESTS
// FIFO + wrap-around using modulo
// ============================================================

class IrrigationQueue
{
private:
    IrrigationRequest requests[MAX_QUEUE];
    int front;
    int rear;
    int count;

public:
    IrrigationQueue()
    {
        front = 0;
        rear = 0;
        count = 0;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == MAX_QUEUE;
    }

    int getCount()
    {
        return count;
    }

    bool containsField(int fieldId)
    {
        for (int i = 0; i < count; i++)
        {
            int index = (front + i) % MAX_QUEUE;

            if (requests[index].fieldId == fieldId)
                return true;
        }

        return false;
    }

    void enqueue(int fieldId, const char fieldName[], int minutes)
    {
        if (isFull())
        {
            cout << "Irrigation queue is full.\n";
            return;
        }

        if (containsField(fieldId))
        {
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

    void dequeue()
    {
        if (isEmpty())
        {
            cout << "No pending irrigation requests.\n";
            return;
        }

        cout << "Processing FRONT request -> Field "
             << requests[front].fieldId
             << " (" << requests[front].fieldName << ")"
             << " for "
             << requests[front].minutes
             << " minutes.\n";

        front = (front + 1) % MAX_QUEUE;
        count--;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Irrigation queue is empty.\n";
            return;
        }

        cout << "\nFRONT -> ";

        for (int i = 0; i < count; i++)
        {
            int index = (front + i) % MAX_QUEUE;

            cout << "[Field "
                 << requests[index].fieldId
                 << ", "
                 << requests[index].minutes
                 << " min]";

            if (i != count - 1)
                cout << " -> ";
        }

        cout << " <- REAR\n";

        cout << "front index = " << front
             << " | rear index = " << rear
             << " | size = " << count
             << endl;
    }

    int totalMinutes()
    {
        int total = 0;

        for (int i = 0; i < count; i++)
        {
            int index = (front + i) % MAX_QUEUE;
            total += requests[index].minutes;
        }

        return total;
    }
};

// ============================================================
// 3. HASH TABLE - SYMPTOM BASED DISEASE LOOKUP
// Separate chaining is used for collisions
// ============================================================

class HashTable
{
private:
    class Node
    {
    public:
        char symptom[30];
        char disease[60];
        char advice[140];
        Node* next;

        Node(const char s[], const char d[], const char a[])
        {
            strcpy(symptom, s);
            strcpy(disease, d);
            strcpy(advice, a);
            next = NULL;
        }
    };

    Node* table[HASH_SIZE];

    int hashFunction(const char key[])
    {
        int sum = 0;

        for (int i = 0; key[i] != '\0'; i++)
        {
            sum += key[i];
        }

        return sum % HASH_SIZE;
    }

public:
    HashTable()
    {
        for (int i = 0; i < HASH_SIZE; i++)
        {
            table[i] = NULL;
        }

        insert(
            "yellowing",
            "Possible nutrient deficiency",
            "Check soil nutrients and crop water condition."
        );

        insert(
            "brownspots",
            "Possible leaf spot disease",
            "Inspect affected leaves and confirm with crop-specific guidance."
        );

        insert(
            "wilting",
            "Possible water stress or root problem",
            "Check soil moisture and inspect roots."
        );

        insert(
            "whitepatches",
            "Possible powdery mildew",
            "Improve airflow and confirm disease before treatment."
        );

        insert(
            "stuntedgrowth",
            "Possible nutrient or root issue",
            "Check nutrients, soil condition and crop growth stage."
        );
    }

    ~HashTable()
    {
        for (int i = 0; i < HASH_SIZE; i++)
        {
            Node* current = table[i];

            while (current != NULL)
            {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insert(
        const char symptom[],
        const char disease[],
        const char advice[]
    )
    {
        int index = hashFunction(symptom);

        Node* current = table[index];

        // Update if key already exists
        while (current != NULL)
        {
            if (strcmp(current->symptom, symptom) == 0)
            {
                strcpy(current->disease, disease);
                strcpy(current->advice, advice);
                return;
            }

            current = current->next;
        }

        // Insert new node at beginning of chain
        Node* newNode =
            new Node(symptom, disease, advice);

        newNode->next = table[index];
        table[index] = newNode;
    }

    bool search(const char symptom[], bool showBucket = true)
    {
        int index = hashFunction(symptom);

        if (showBucket)
        {
            cout << "Hash index = "
                 << index
                 << endl;
        }

        Node* current = table[index];
        int chainPosition = 1;

        while (current != NULL)
        {
            if (strcmp(current->symptom, symptom) == 0)
            {
                cout << "Found at chain position "
                     << chainPosition
                     << endl;

                cout << "Possible match: "
                     << current->disease
                     << endl;

                cout << "Guidance: "
                     << current->advice
                     << endl;

                return true;
            }

            current = current->next;
            chainPosition++;
        }

        cout << "No matching symptom found.\n";
        return false;
    }

    void display()
    {
        cout << "\n--- HASH TABLE WITH SEPARATE CHAINING ---\n";

        for (int i = 0; i < HASH_SIZE; i++)
        {
            cout << "Bucket "
                 << i
                 << ": ";

            Node* current = table[i];

            if (current == NULL)
            {
                cout << "EMPTY";
            }

            else
            {
                while (current != NULL)
                {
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

// ============================================================
// MEMBER 2 - SUPPORT FUNCTIONS FOR DAY 1
// ============================================================

void fertilizerRecommendation()
{
    float n, p, k;

    cout << "\nEnter Soil N: ";
    cin >> n;

    cout << "Enter Soil P: ";
    cin >> p;

    cout << "Enter Soil K: ";
    cin >> k;

    cout << "\nFertilizer Guidance:\n";

    bool low = false;

    if (n < 40)
    {
        cout << "- Nitrogen appears low.\n";
        low = true;
    }

    if (p < 20)
    {
        cout << "- Phosphorus appears low.\n";
        low = true;
    }

    if (k < 20)
    {
        cout << "- Potassium appears low.\n";
        low = true;
    }

    if (!low)
    {
        cout << "- No obvious low NPK value using project thresholds.\n";
    }
}

void weatherBasedFarming()
{
    float temperature;
    float humidity;
    float rain;

    cout << "\nEnter Temperature (C): ";
    cin >> temperature;

    cout << "Enter Humidity (%): ";
    cin >> humidity;

    cout << "Enter Rainfall (mm): ";
    cin >> rain;

    cout << "\nWeather-Based Guidance:\n";

    if (rain >= 10)
        cout << "- Rain expected: review or delay irrigation.\n";

    if (temperature > 35)
        cout << "- Hot conditions: monitor heat and water stress.\n";

    if (humidity > 80)
        cout << "- High humidity: monitor fungal disease conditions.\n";

    if (rain < 2 && temperature > 30)
        cout << "- Hot and dry: check soil moisture regularly.\n";
}

// ============================================================
// MAIN - MEMBER 2 DAY 1 TEST PROGRAM
// ============================================================

int main()
{
    MaxHeap alertHeap;
    IrrigationQueue irrigationQueue;
    HashTable diseaseTable;

    int choice;

    do
    {
        cout << "\n========================================\n";
        cout << " AGRISENSE - MEMBER 2 - DAY 1\n";
        cout << "========================================\n";

        cout << "1. Add Priority Alert\n";
        cout << "2. Show Highest Priority Alert\n";
        cout << "3. Remove Highest Priority Alert\n";
        cout << "4. Display Heap\n";

        cout << "5. Add Irrigation Request\n";
        cout << "6. Process Irrigation Request\n";
        cout << "7. Display Irrigation Queue\n";

        cout << "8. Search Disease Symptom\n";
        cout << "9. Display Hash Table\n";
        cout << "10. Add / Update Disease Record\n";

        cout << "11. Fertilizer Guidance\n";
        cout << "12. Weather Guidance\n";

        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int fieldId;
            int priority;
            char message[100];

            cout << "Field ID: ";
            cin >> fieldId;

            cout << "Priority (1-10): ";
            cin >> priority;

            cin.ignore(1000, '\n');

            cout << "Alert message: ";
            cin.getline(message, 100);

            alertHeap.insert(
                fieldId,
                priority,
                message
            );
        }

        else if (choice == 2)
        {
            alertHeap.showHighestPriority();
        }

        else if (choice == 3)
        {
            alertHeap.removeHighestPriority();
        }

        else if (choice == 4)
        {
            alertHeap.display();
        }

        else if (choice == 5)
        {
            int id;
            int minutes;
            char name[40];

            cout << "Field ID: ";
            cin >> id;

            cin.ignore(1000, '\n');

            cout << "Field Name: ";
            cin.getline(name, 40);

            cout << "Irrigation Minutes: ";
            cin >> minutes;

            irrigationQueue.enqueue(
                id,
                name,
                minutes
            );
        }

        else if (choice == 6)
        {
            irrigationQueue.dequeue();
        }

        else if (choice == 7)
        {
            irrigationQueue.display();

            cout << "Total Queue Time: "
                 << irrigationQueue.totalMinutes()
                 << " minutes\n";
        }

        else if (choice == 8)
        {
            char symptom[30];

            cout << "Enter symptom: ";
            cin >> symptom;

            diseaseTable.search(
                symptom,
                true
            );
        }

        else if (choice == 9)
        {
            diseaseTable.display();
        }

        else if (choice == 10)
        {
            char symptom[30];
            char disease[60];
            char advice[140];

            cout << "Symptom key: ";
            cin >> symptom;

            cin.ignore(1000, '\n');

            cout << "Disease / Cause: ";
            cin.getline(disease, 60);

            cout << "Advice: ";
            cin.getline(advice, 140);

            diseaseTable.insert(
                symptom,
                disease,
                advice
            );

            cout << "Record added/updated.\n";
        }

        else if (choice == 11)
        {
            fertilizerRecommendation();
        }

        else if (choice == 12)
        {
            weatherBasedFarming();
        }

        else if (choice == 0)
        {
            cout << "Member 2 Day 1 module complete.\n";
        }

        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
