#include <iostream>
#include <climits>
using namespace std;

// ==================== GRAPH STRUCTURES ====================

struct vertex;
struct edge;

vertex* findVertex(char data);

struct vertex
{
    char data;
    vertex* next = NULL;
    edge* edgelist = NULL;

    vertex() {}
    vertex(char c)
    {
        data = c;
        next = NULL;
        edgelist = NULL;
    }
} * Graph = NULL;

struct edge
{
    int weight = 0;
    vertex* v = NULL;
    edge* next = NULL;
};

vertex* findVertex(char data)
{
    vertex* temp = Graph;
    while (temp != NULL)
    {
        if (temp->data == data)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

bool isEdgeExists(vertex* src, vertex* dest)
{
    edge* currEdge = src->edgelist;
    while (currEdge)
    {
        if (currEdge->v == dest)
            return true;
        currEdge = currEdge->next;
    }
    return false;
}

void addVertex(char data)
{
    if (findVertex(data) != NULL)
    {
        cout << "Vertex '" << data << "' already exists!\n";
        return;
    }
    vertex* newVertex = new vertex(data);
    if (Graph == NULL)
        Graph = newVertex;
    else
    {
        vertex* temp = Graph;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newVertex;
    }
    cout << "Vertex '" << data << "' added successfully.\n";
}

void addEdge(char src, char dest, int wtg)
{
    vertex* u = findVertex(src);
    vertex* v = findVertex(dest);

    if (u == NULL || v == NULL)
    {
        cout << "Error: One or both vertices not found!\n";
        return;
    }
    if (isEdgeExists(u, v))
    {
        cout << "Edge already exists b/w " << src << " & " << dest << endl;
        return;
    }
    edge* newEdge = new edge;
    newEdge->weight = wtg;
    newEdge->v = v;
    newEdge->next = NULL;

    if (u->edgelist == NULL)
        u->edgelist = newEdge;
    else
    {
        edge* temp = u->edgelist;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newEdge;
    }
}

void addUndirectedEdge(char src, char dest, int wtg)
{
    addEdge(src, dest, wtg);
    addEdge(dest, src, wtg);
    cout << "Undirected Edge added between '" << src << "' and '" << dest << "'.\n";
}

void displayGraph()
{
    if (Graph == NULL)
    {
        cout << "Graph is empty!\n";
        return;
    }
    cout << "\n--- Adjacency List ---\n";
    vertex* tempV = Graph;
    while (tempV != NULL)
    {
        cout << tempV->data << " -> ";
        edge* tempE = tempV->edgelist;
        while (tempE != NULL)
        {
            cout << tempE->v->data << " (" << tempE->weight << ")  ";
            tempE = tempE->next;
        }
        cout << endl;
        tempV = tempV->next;
    }
    cout << "----------------------\n";
}

// ==================== PRIM'S ALGORITHM ====================

// Structure to store MST result
struct MSTEdge
{
    char src;
    char dest;
    int weight;
    MSTEdge* next;
};

// Function to get weight between two vertices
int getWeight(char src, char dest)
{
    vertex* u = findVertex(src);
    if (u == NULL) return INT_MAX;
    
    edge* temp = u->edgelist;
    while (temp != NULL)
    {
        if (temp->v->data == dest)
            return temp->weight;
        temp = temp->next;
    }
    return INT_MAX;
}

// Function to find vertex with minimum key value
char minKeyVertex(char vertices[], int key[], bool inMST[], int count)
{
    int min = INT_MAX;
    char minVertex = '\0';
    
    for (int i = 0; i < count; i++)
    {
        if (inMST[i] == false && key[i] < min)
        {
            min = key[i];
            minVertex = vertices[i];
        }
    }
    return minVertex;
}

// Function to find index of a vertex
int findVertexIndex(char vertices[], char v, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (vertices[i] == v)
            return i;
    }
    return -1;
}

void primMST(char startVertex)
{
    if (Graph == NULL)
    {
        cout << "Graph is empty! Add vertices and edges first.\n";
        return;
    }

    // Count total vertices
    int totalVertices = 0;
    vertex* temp = Graph;
    while (temp != NULL)
    {
        totalVertices++;
        temp = temp->next;
    }

    // Create arrays for vertices, key, parent, and visited
    char vertices[20];
    int key[20];
    char parent[20];
    bool inMST[20];
    
    // Store all vertices in array
    int index = 0;
    vertex* vTemp = Graph;
    while (vTemp != NULL && index < 20)
    {
        vertices[index] = vTemp->data;
        vTemp = vTemp->next;
        index++;
    }

    // Initialize all keys as INFINITE and inMST as false
    for (int i = 0; i < totalVertices; i++)
    {
        key[i] = INT_MAX;
        inMST[i] = false;
        parent[i] = '\0';
    }

    // Find start vertex index
    int startIndex = findVertexIndex(vertices, startVertex, totalVertices);
    if (startIndex == -1)
    {
        cout << "Start vertex not found!\n";
        return;
    }

    // Set key of start vertex as 0
    key[startIndex] = 0;
    parent[startIndex] = '\0';

    cout << "\n--- Running Prim's Algorithm ---\n";
    cout << "Starting from vertex: " << startVertex << "\n\n";

    MSTEdge* mstResult = NULL;
    int totalWeight = 0;
    int edgesAdded = 0;

    // Prim's algorithm
    for (int count = 0; count < totalVertices; count++)
    {
        // Pick the minimum key vertex not yet included
        char u = minKeyVertex(vertices, key, inMST, totalVertices);
        if (u == '\0')
            break;
            
        int uIndex = findVertexIndex(vertices, u, totalVertices);
        inMST[uIndex] = true;

        // Add to MST (except first vertex)
        if (parent[uIndex] != '\0')
        {
            int weight = getWeight(parent[uIndex], u);
            
            // Add to result list
            MSTEdge* newEdge = new MSTEdge;
            newEdge->src = parent[uIndex];
            newEdge->dest = u;
            newEdge->weight = weight;
            newEdge->next = NULL;
            
            if (mstResult == NULL)
                mstResult = newEdge;
            else
            {
                MSTEdge* tempEdge = mstResult;
                while (tempEdge->next != NULL)
                    tempEdge = tempEdge->next;
                tempEdge->next = newEdge;
            }
            
            totalWeight += weight;
            edgesAdded++;
            cout << "Selected: " << parent[uIndex] << " - " << u << " : " << weight << endl;
        }

        // Update key values of adjacent vertices
        vertex* uVertex = findVertex(u);
        edge* e = uVertex->edgelist;
        
        while (e != NULL)
        {
            char v = e->v->data;
            int vIndex = findVertexIndex(vertices, v, totalVertices);
            int weight = e->weight;
            
            if (inMST[vIndex] == false && weight < key[vIndex])
            {
                key[vIndex] = weight;
                parent[vIndex] = u;
            }
            e = e->next;
        }
    }

    // Display result
    if (edgesAdded == totalVertices - 1)
    {
        cout << "\n--- Prim's MST Result ---\n";
        cout << "Edge \tWeight\n";
        MSTEdge* current = mstResult;
        while (current != NULL)
        {
            cout << current->src << " - " << current->dest << " \t" << current->weight << endl;
            current = current->next;
        }
        cout << "Total Weight of MST: " << totalWeight << endl;
        cout << "MST Successfully Found! (Edges: " << edgesAdded << ")\n";
    }
    else
    {
        cout << "\nGraph is not connected. MST not possible.\n";
    }
}

// ==================== MAIN ====================

void printMenu()
{
    cout << "\n========== PRIM'S ALGORITHM MENU ==========\n";
    cout << "1. Add Vertex\n";
    cout << "2. Add Undirected Edge\n";
    cout << "3. Display Graph\n";
    cout << "4. Run Prim's Algorithm (MST)\n";
    cout << "5. Setup Default Graph (0-8)\n";
    cout << "6. Setup Simple Graph (A-E)\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

void setupDefaultGraph()
{
    addVertex('0');
    addVertex('1');
    addVertex('2');
    addVertex('3');
    addVertex('4');
    addVertex('5');
    addVertex('6');
    addVertex('7');
    addVertex('8');

    addUndirectedEdge('0', '1', 4);
    addUndirectedEdge('0', '7', 8);
    addUndirectedEdge('1', '2', 8);
    addUndirectedEdge('1', '7', 11);
    addUndirectedEdge('2', '3', 7);
    addUndirectedEdge('2', '8', 2);
    addUndirectedEdge('3', '4', 9);
    addUndirectedEdge('3', '5', 14);
    addUndirectedEdge('4', '5', 10);
    addUndirectedEdge('5', '6', 2);
    addUndirectedEdge('6', '7', 1);
    addUndirectedEdge('6', '8', 6);
    addUndirectedEdge('7', '8', 7);

    cout << "\nDefault graph setup successfully!\n";
    displayGraph();
}

void setupSimpleGraph()
{
    addVertex('A');
    addVertex('B');
    addVertex('C');
    addVertex('D');
    addVertex('E');

    addUndirectedEdge('A', 'B', 2);
    addUndirectedEdge('A', 'D', 6);
    addUndirectedEdge('B', 'C', 3);
    addUndirectedEdge('B', 'D', 8);
    addUndirectedEdge('B', 'E', 5);
    addUndirectedEdge('C', 'E', 7);
    addUndirectedEdge('D', 'E', 9);

    cout << "\nSimple graph setup successfully!\n";
    displayGraph();
}

int main()
{
    int choice;
    char v1, v2, start;
    int wtg;

    cout << "WELCOME TO PRIM'S ALGORITHM IMPLEMENTATION\n";
    cout << "=========================================\n";

    while (true)
    {
        printMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter vertex name: ";
            cin >> v1;
            addVertex(v1);
            break;

        case 2:
            cout << "Enter source, destination and weight: ";
            cin >> v1 >> v2 >> wtg;
            addUndirectedEdge(v1, v2, wtg);
            break;

        case 3:
            displayGraph();
            break;

        case 4:
            cout << "Enter starting vertex: ";
            cin >> start;
            primMST(start);
            break;

        case 5:
            setupDefaultGraph();
            break;

        case 6:
            setupSimpleGraph();
            break;

        case 7:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}