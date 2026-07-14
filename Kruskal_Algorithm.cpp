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

// ==================== KRUSKAL'S ALGORITHM ====================

struct EdgePair
{
    char src;
    char dest;
    int weight;
    EdgePair* next;
};

EdgePair* sortedEdgeList = NULL;

void insertSortedEdge(char src, char dest, int weight)
{
    EdgePair* newEdge = new EdgePair;
    newEdge->src = src;
    newEdge->dest = dest;
    newEdge->weight = weight;
    newEdge->next = NULL;

    if (sortedEdgeList == NULL || sortedEdgeList->weight > weight)
    {
        newEdge->next = sortedEdgeList;
        sortedEdgeList = newEdge;
    }
    else
    {
        EdgePair* curr = sortedEdgeList;
        while (curr->next != NULL && curr->next->weight <= weight)
        {
            curr = curr->next;
        }
        newEdge->next = curr->next;
        curr->next = newEdge;
    }
}

void createSortedEdgeListFromGraph()
{
    while (sortedEdgeList)
    {
        EdgePair* temp = sortedEdgeList;
        sortedEdgeList = sortedEdgeList->next;
        delete temp;
    }

    vertex* u = Graph;
    while (u != NULL)
    {
        edge* e = u->edgelist;
        while (e != NULL)
        {
            // prevent undirected graph duplicate edges 
            if (u->data < e->v->data)
            {
                insertSortedEdge(u->data, e->v->data, e->weight);
            }
            e = e->next;
        }
        u = u->next;
    }
}

// Disjoint Set (Linked List based)
struct SetNode
{
    char data;
    SetNode* next;
};

struct HeadNode
{
    SetNode* head;
    SetNode* tail;
    HeadNode* nextHead;
};

HeadNode* headList = NULL;

HeadNode* findSetHead(char data)
{
    HeadNode* hCurr = headList;
    while (hCurr != NULL)
    {
        SetNode* curr = hCurr->head;
        while (curr != NULL)
        {
            if (curr->data == data)
                return hCurr;
            curr = curr->next;
        }
        hCurr = hCurr->nextHead;
    }
    return NULL;
}

void addToSet(HeadNode* h, char data)
{
    SetNode* newNode = new SetNode();
    newNode->data = data;
    newNode->next = NULL;
    h->tail->next = newNode;
    h->tail = newNode;
}

void createNewSet(char data1, char data2)
{
    SetNode* n1 = new SetNode();
    n1->data = data1;
    n1->next = NULL;
    SetNode* n2 = new SetNode();
    n2->data = data2;
    n2->next = NULL;
    n1->next = n2;

    HeadNode* h = new HeadNode();
    h->head = n1;
    h->tail = n2;
    h->nextHead = headList;
    headList = h;
}

void mergeSets(HeadNode* h1, HeadNode* h2)
{
    h1->tail->next = h2->head;
    h1->tail = h2->tail;

    if (headList == h2)
    {
        headList = h2->nextHead;
    }
    else
    {
        HeadNode* curr = headList;
        while (curr != NULL && curr->nextHead != h2)
        {
            curr = curr->nextHead;
        }
        if (curr != NULL)
        {
            curr->nextHead = h2->nextHead;
        }
    }
    delete h2;
}

void kruskalMST()
{
    if (Graph == NULL)
    {
        cout << "Graph is empty! Add vertices and edges first.\n";
        return;
    }

    createSortedEdgeListFromGraph();

    cout << "\n--- Sorted Edges (Weight-wise) ---\n";
    EdgePair* temp = sortedEdgeList;
    while (temp)
    {
        cout << temp->src << " - " << temp->dest << " : " << temp->weight << endl;
        temp = temp->next;
    }

    cout << "\n--- Running Kruskal's Algorithm ---\n";

    int totalVertices = 0;
    vertex* vCount = Graph;
    while (vCount)
    {
        totalVertices++;
        vCount = vCount->next;
    }

    int edgesSelected = 0;
    int totalWeight = 0;
    EdgePair* currEdge = sortedEdgeList;

    while (currEdge != NULL && edgesSelected < totalVertices - 1)
    {
        char v1 = currEdge->src;
        char v2 = currEdge->dest;
        int w = currEdge->weight;

        HeadNode* h1 = findSetHead(v1);
        HeadNode* h2 = findSetHead(v2);

        if (h1 == NULL && h2 == NULL)
        {
            createNewSet(v1, v2);
            cout << "Selected: " << v1 << " - " << v2 << " (New Set Created)" << endl;
            edgesSelected++;
            totalWeight += w;
        }
        else if (h1 != NULL && h2 == NULL)
        {
            addToSet(h1, v2);
            cout << "Selected: " << v1 << " - " << v2 << " (Added to existing set)" << endl;
            edgesSelected++;
            totalWeight += w;
        }
        else if (h1 == NULL && h2 != NULL)
        {
            addToSet(h2, v1);
            cout << "Selected: " << v1 << " - " << v2 << " (Added to existing set)" << endl;
            edgesSelected++;
            totalWeight += w;
        }
        else
        {
            if (h1 == h2)
            {
                cout << "Skipped: " << v1 << " - " << v2 << " (Creates Cycle)" << endl;
            }
            else
            {
                mergeSets(h1, h2);
                cout << "Selected: " << v1 << " - " << v2 << " (Sets Merged)" << endl;
                edgesSelected++;
                totalWeight += w;
            }
        }
        currEdge = currEdge->next;
    }

    if (edgesSelected == totalVertices - 1)
    {
        cout << "\nMST Successfully Found! (Edges: " << edgesSelected << ")\n";
        cout << "Weight of MST: " << totalWeight << endl;
    }
    else
    {
        cout << "\nGraph is not connected. MST not possible.\n";
    }
}

// ==================== MAIN ====================

void printMenu()
{
    cout << "\n========== KRUSKAL'S ALGORITHM MENU ==========\n";
    cout << "1. Add Vertex\n";
    cout << "2. Add Undirected Edge\n";
    cout << "3. Display Graph\n";
    cout << "4. Run Kruskal's Algorithm (MST)\n";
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
    char v1, v2;
    int wtg;

    cout << "WELCOME TO KRUSKAL'S ALGORITHM IMPLEMENTATION\n";
    cout << "===========================================\n";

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
            kruskalMST();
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