#include <iostream>
#include <cstring>
using namespace std;

const int MAX_GRAPH = 25;

class FarmGraph
{
private:
    int ids[MAX_GRAPH];
    char names[MAX_GRAPH][40];
    bool active[MAX_GRAPH];
    int adj[MAX_GRAPH][MAX_GRAPH];
    int vertexCount;

    int findIndex(int id)
    {
        for (int i = 0; i < vertexCount; i
                return i;
        }
++)
        {
            if (active[i] && ids[i] == id)
        return -1;
    }

public:
    FarmGraph()
    {
        vertexCount = 0;

        for (int i = 0; i < MAX_GRAPH; i++)
        {
            ids[i] = -1;
            strcpy(names[i], "");
            active[i] = false;

            for (int j = 0; j < MAX_GRAPH; j++)
                adj[i][j] = 0;
        }

        addLocation(0, "Main Reservoir");
    }

    bool addLocation(int id, const char name[])
    {
        if (findIndex(id) != -1)
            return false;

        if (vertexCount == MAX_GRAPH)
        {
            cout << "Graph is full.\n";
            return false;
        }

        ids[vertexCount] = id;
        strcpy(names[vertexCount], name);
        active[vertexCount] = true;
        vertexCount++;

        return true;
    }

    bool removeLocation(int id)
    {
        int index = findIndex(id);

        if (index == -1)
            return false;

        active[index] = false;

        for (int i = 0; i < vertexCount; i++)
        {
            adj[index][i] = 0;
            adj[i][index] = 0;
        }

        return true;
    }

    void addEdge(int id1, int id2)
    {
        int a = findIndex(id1);
        int b = findIndex(id2);

        if (a == -1 || b == -1)
        {
            cout << "Both locations must exist.\n";
            return;
        }

        adj[a][b] = 1;
        adj[b][a] = 1;

        cout << "Connection added.\n";
    }

    void blockEdge(int id1, int id2)
    {
        int a = findIndex(id1);
        int b = findIndex(id2);

        if (a == -1 || b == -1)
        {
            cout << "Location not found.\n";
            return;
        }

        adj[a][b] = 0;
        adj[b][a] = 0;

        cout << "Connection blocked.\n";
    }

    void display()
    {
        cout << "\n--- FARM WATER NETWORK ---\n";

        for (int i = 0; i < vertexCount; i++)
        {
            if (!active[i])
                continue;

            cout << ids[i]
                 << " (" << names[i] << ") -> ";

            bool found = false;

            for (int j = 0; j < vertexCount; j++)
            {
                if (active[j] && adj[i][j] == 1)
                {
                    cout << ids[j] << " ";
                    found = true;
                }
            }

            if (!found)
                cout << "No connections";

            cout << endl;
        }
    }

    bool bfsShortestRoute(int sourceId, int destinationId)
    {
        int source = findIndex(sourceId);
        int destination = findIndex(destinationId);

        if (source == -1 || destination == -1)
        {
            cout << "Source or destination not found.\n";
            return false;
        }

        bool visited[MAX_GRAPH];
        int parent[MAX_GRAPH];
        int queue[MAX_GRAPH];

        int front = 0;
        int rear = 0;

        for (int i = 0; i < MAX_GRAPH; i++)
        {
            visited[i] = false;
            parent[i] = -1;
        }

        visited[source] = true;
        queue[rear] = source;
        rear++;

        cout << "BFS Visit Order: ";

        while (front < rear)
        {
            int current = queue[front];
            front++;

            cout << ids[current] << " ";

            if (current == destination)
                break;

            for (int i = 0; i < vertexCount; i++)
            {
                if (active[i] &&
                    adj[current][i] == 1 &&
                    !visited[i])
                {
                    visited[i] = true;
                    parent[i] = current;

                    queue[rear] = i;
                    rear++;
                }
            }
        }

        cout << endl;

        if (!visited[destination])
        {
            cout << "No water route available.\n";
            return false;
        }

        int path[MAX_GRAPH];
        int pathSize = 0;
        int current = destination;

        while (current != -1)
        {
            path[pathSize] = current;
            pathSize++;
            current = parent[current];
        }

        cout << "Shortest Route: ";

        for (int i = pathSize - 1; i >= 0; i--)
        {
            cout << names[path[i]]
                 << "(" << ids[path[i]] << ")";

            if (i != 0)
                cout << " -> ";
        }

        cout << "\nTotal Hops: "
             << pathSize - 1 << endl;

        return true;
    }
};

int main()
{
    FarmGraph graph;

    graph.addLocation(101, "NorthField");
    graph.addLocation(102, "EastField");
    graph.addLocation(103, "SouthField");
    graph.addLocation(104, "WestField");
    graph.addLocation(105, "CanalField");

    graph.addEdge(0, 101);
    graph.addEdge(101, 102);
    graph.addEdge(101, 103);
    graph.addEdge(102, 104);
    graph.addEdge(102, 105);

    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << " MEMBER 2 - DAY 2\n";
        cout << " GRAPH + BFS WATER ROUTING\n";
        cout << "=================================\n";
        cout << "1. Display Graph\n";
        cout << "2. Add Connection\n";
        cout << "3. Block Connection\n";
        cout << "4. BFS Shortest Route\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        if (choice == 1)
        {
            graph.display();
        }
        else if (choice == 2)
        {
            int a, b;

            cout << "First ID: ";
            cin >> a;

            cout << "Second ID: ";
            cin >> b;

            graph.addEdge(a, b);
        }
        else if (choice == 3)
        {
            int a, b;

            cout << "First ID: ";
            cin >> a;

            cout << "Second ID: ";
            cin >> b;

            graph.blockEdge(a, b);
        }
        else if (choice == 4)
        {
            int source, destination;

            cout << "Source ID: ";
            cin >> source;

            cout << "Destination ID: ";
            cin >> destination;

            graph.bfsShortestRoute(source, destination);
        }
        else if (choice == 0)
        {
            cout << "Member 2 Day 2 complete.\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
