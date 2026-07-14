#include <iostream>
#include <queue>
#include <stack>  // Added for DFS
using namespace std;

struct vertex;

struct edge
{
    vertex *V;
    edge *next;
};

struct vertex
{
    int data;
    vertex *next;
    edge *edgelist;
    bool visited;
    vertex* parent;  // For path finding
};

vertex *head = NULL;
int vertexCount = 0;
int edgeCount = 0;

void addVertex(int data)
{
    vertex *tempV = new vertex();
    tempV->data = data;
    tempV->next = NULL;
    tempV->edgelist = NULL;
    tempV->visited = false;
    tempV->parent = NULL;

    if (head == NULL)
    {
        head = tempV;
    }
    else
    {
        vertex *current = head;
        while (current->next != NULL)
        {
           current = current->next;
        }
        current->next = tempV;
    }
    vertexCount++;
}

vertex* findVertex(int value)
{
    vertex *temp = head;
    while (temp != NULL)
    {
        if (temp->data == value)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// Search vertex by value (returns vertex*)
vertex* searchVertex(int key)
{
    vertex *temp = head;
    while (temp != NULL)
    {
        if (temp->data == key)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// Find neighbours (returns array of vertices)
int findNeighbours(vertex* v, vertex* result[], int maxSize)
{
    int count = 0;
    
    if (v == NULL || result == NULL) return 0;
    
    edge* e = v->edgelist;
    while (e != NULL && count < maxSize)
    {
        result[count] = e->V;
        count++;
        e = e->next;
    }
    
    return count;  // Return actual number of neighbours
}

void addUndirectedEdge(int source, int destination)
{
    vertex *v1 = findVertex(source);
    vertex *v2 = findVertex(destination);

    if (v1 == NULL || v2 == NULL)
    {
        cout << "Vertex not found!" << endl;
        return;
    }

    edge *temp1 = new edge();
    temp1->V = v2;
    temp1->next = v1->edgelist;
    v1->edgelist = temp1;

    edge *temp2 = new edge();
    temp2->V = v1;
    temp2->next = v2->edgelist;
    v2->edgelist = temp2;

    edgeCount++;
}

void addDirectedEdge(int source, int destination)
{
    vertex *v1 = findVertex(source);
    vertex *v2 = findVertex(destination);

    if (v1 == NULL || v2 == NULL)
    {
        cout << "Vertex not found!" << endl;
        return;
    }

    edge *temp = new edge();
    temp->V = v2;
    temp->next = v1->edgelist;
    v1->edgelist = temp;

    edgeCount++;
}

void removeEdge(vertex* v1, vertex* v2)
{
    if (v1 == NULL || v2 == NULL) return;
    
    // Remove from v1's edge list
    edge* curr = v1->edgelist;
    edge* prev = NULL;
    
    while (curr != NULL) {
        if (curr->V == v2) {
            if (prev == NULL)
                v1->edgelist = curr->next;
            else
                prev->next = curr->next;
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }
    
    // Remove from v2's edge list (undirected graph)
    curr = v2->edgelist;
    prev = NULL;
    
    while (curr != NULL) {
        if (curr->V == v1) {
            if (prev == NULL)
                v2->edgelist = curr->next;
            else
                prev->next = curr->next;
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    edgeCount--;
}

void removeVertex(vertex* v)
{
    if (v == NULL || head == NULL) return;
    
    // First: Remove all edges connected to v
    vertex* temp = head;
    while (temp != NULL) {
        if (temp != v) {
            removeEdge(temp, v);
        }
        temp = temp->next;
    }
    
    // Second: Remove v from vertex list
    vertex* curr = head;
    vertex* prev = NULL;
    
    while (curr != NULL) {
        if (curr == v) {
            if (prev == NULL)
                head = curr->next;
            else
                prev->next = curr->next;
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }
    
    vertexCount--;
}

int getInDegree(int data)
{
    vertex *target = findVertex(data);
    if (target == NULL)
    {
        cout << "Vertex not found!" << endl;
        return -1;
    }

    int count = 0;
    vertex *temp = head;

    while (temp != NULL)
    {
        edge *e = temp->edgelist;

        while (e != NULL)
        {
            if (e->V == target)
                count++;

            e = e->next;
        }

        temp = temp->next;
    }

    return count;
}

int getOutDegree(int data)
{
    vertex *v = findVertex(data);
    if (v == NULL)
    {
        cout << "Vertex not found!" << endl;
        return -1;
    }

    int count = 0;
    edge *temp = v->edgelist;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

int getDegree(int data)
{
    vertex *v = findVertex(data);
    if (v == NULL)
    {
        cout << "Vertex not found!" << endl;
        return -1;
    }

    int count = 0;
    edge *temp = v->edgelist;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

bool isAdjacent(vertex* v1, vertex* v2)
{
    if (v1 == NULL || v2 == NULL) return false;
    
    // Check v1's edge list
    edge* e = v1->edgelist;
    while (e != NULL) {
        if (e->V == v2) return true;
        e = e->next;
    }
    
    // Check v2's edge list (for undirected graph)
    e = v2->edgelist;
    while (e != NULL) {
        if (e->V == v1) return true;
        e = e->next;
    }
    
    return false;
}

int getVertices()
{
    return vertexCount;
}

int getEdges()
{
    return edgeCount;
}

// ==================== DFS IMPLEMENTATION ====================

// Iterative DFS using stack
void DFS_iterative(int start)
{
    vertex *startVertex = findVertex(start);
    if (startVertex == NULL)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }

    // Reset visited
    vertex *temp = head;
    while (temp != NULL)
    {
        temp->visited = false;
        temp = temp->next;
    }

    stack<vertex*> s;
    s.push(startVertex);

    cout << "DFS Traversal (Iterative): ";
    
    while (!s.empty())
    {
        vertex *current = s.top();
        s.pop();

        // If already visited, skip
        if (current->visited)
            continue;

        current->visited = true;
        cout << current->data << " ";

        // Push all unvisited neighbours
        edge *e = current->edgelist;
        while (e != NULL)
        {
            if (!e->V->visited)
            {
                s.push(e->V);
            }
            e = e->next;
        }
    }
    cout << endl;
}

// Recursive DFS helper function
void DFS_recursive_helper(vertex* v)
{
    if (v == NULL) return;
    
    v->visited = true;
    cout << v->data << " ";
    
    edge* e = v->edgelist;
    while (e != NULL)
    {
        if (!e->V->visited)
        {
            DFS_recursive_helper(e->V);
        }
        e = e->next;
    }
}

// Recursive DFS (wrapper)
void DFS_recursive(int start)
{
    vertex *startVertex = findVertex(start);
    if (startVertex == NULL)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }

    // Reset visited
    vertex *temp = head;
    while (temp != NULL)
    {
        temp->visited = false;
        temp = temp->next;
    }

    cout << "DFS Traversal (Recursive): ";
    DFS_recursive_helper(startVertex);
    cout << endl;
}

// =========================================================

void BFS(int start)
{
    vertex *startVertex = findVertex(start);
    if (startVertex == NULL)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }

    vertex *temp = head;
    while (temp != NULL)
    {
        temp->visited = false;
        temp = temp->next;
    }

    queue<vertex*> q;

    startVertex->visited = true;
    q.push(startVertex);

    cout << "BFS Traversal: ";
    while (!q.empty())
    {
        vertex *current = q.front();
        q.pop();

        cout << current->data << " ";

        edge *e = current->edgelist;
        while (e != NULL)
        {
            if (!e->V->visited)
            {
                e->V->visited = true;
                q.push(e->V);
            }
            e = e->next;
        }
    }
    cout << endl;
}

bool findPath(vertex* start, vertex* end)
{
    if (start == NULL || end == NULL) return false;
    if (start == end) return true;
    
    // Reset visited
    vertex* temp = head;
    while (temp != NULL) {
        temp->visited = false;
        temp = temp->next;
    }
    
    queue<vertex*> q;
    start->visited = true;
    q.push(start);
    
    while (!q.empty()) {
        vertex* curr = q.front();
        q.pop();
        
        edge* e = curr->edgelist;
        while (e != NULL) {
            if (!e->V->visited) {
                if (e->V == end) return true;
                e->V->visited = true;
                q.push(e->V);
            }
            e = e->next;
        }
    }
    return false;
}

bool isConnected(vertex* v1, vertex* v2)
{
    if (v1 == NULL || v2 == NULL) return false;
    if (v1 == v2) return true;
    
    // Reset visited
    vertex* temp = head;
    while (temp != NULL) {
        temp->visited = false;
        temp = temp->next;
    }
    
    queue<vertex*> q;
    v1->visited = true;
    q.push(v1);
    
    while (!q.empty()) {
        vertex* curr = q.front();
        q.pop();
        
        edge* e = curr->edgelist;
        while (e != NULL) {
            if (!e->V->visited) {
                if (e->V == v2) return true;
                e->V->visited = true;
                q.push(e->V);
            }
            e = e->next;
        }
    }
    return false;
}

bool isGraphConnected()
{
    if (head == NULL) return true;
    
    // Reset visited
    vertex* temp = head;
    while (temp != NULL) {
        temp->visited = false;
        temp = temp->next;
    }
    
    queue<vertex*> q;
    head->visited = true;
    q.push(head);
    
    while (!q.empty()) {
        vertex* curr = q.front();
        q.pop();
        
        edge* e = curr->edgelist;
        while (e != NULL) {
            if (!e->V->visited) {
                e->V->visited = true;
                q.push(e->V);
            }
            e = e->next;
        }
    }
    
    // Check all visited
    temp = head;
    while (temp != NULL) {
        if (!temp->visited) return false;
        temp = temp->next;
    }
    return true;
}

bool isCyclic()
{
    if (head == NULL) return false;
    
    // Reset visited
    vertex* temp = head;
    while (temp != NULL) {
        temp->visited = false;
        temp = temp->next;
    }
    
    queue<vertex*> q;
    vertex* start = head;
    start->visited = true;
    q.push(start);
    
    while (!q.empty()) {
        vertex* curr = q.front();
        q.pop();
        
        edge* e = curr->edgelist;
        while (e != NULL) {
            if (!e->V->visited) {
                e->V->visited = true;
                q.push(e->V);
            } else {
                return true;
            }
            e = e->next;
        }
    }
    return false;
}

void displayList()
{
    if (head == NULL)
    {
        cout << "List is Empty." << endl;
        return;
    }

    vertex *temp = head;

    while (temp != NULL)
    {
        cout << temp->data << " -> ";

        edge *temp1 = temp->edgelist;

        while (temp1 != NULL)
        {
            cout << temp1->V->data << " ";
            temp1 = temp1->next;
        }

        cout << endl;
        temp = temp->next;
    }
}

void displayVertices()
{
    cout << "Vertices: ";
    vertex *temp = head;
    while (temp != NULL)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int main()
{
    int choice;
    int n, src, dest;
    vertex* v1;
    vertex* v2;
    vertex* neighbours[100];  // Array for neighbours
    int neighbourCount;

    while (true)
    {
        cout << "\n=====================================" << endl;
        cout << "1. Add Vertex" << endl;
        cout << "2. Add Undirected Edge" << endl;
        cout << "3. Add Directed Edge" << endl;
        cout << "4. Get Degree of Vertex" << endl;
        cout << "5. Get InDegree of Vertex" << endl;
        cout << "6. Get OutDegree of Vertex" << endl;
        cout << "7. Display Total Vertices and Edges" << endl;
        cout << "8. Display All Vertices" << endl;
        cout << "9. Search Vertex" << endl;
        cout << "10. Find Neighbours" << endl;
        cout << "11. Check Adjacent Vertices" << endl;
        cout << "12. BFS Traversal" << endl;
        cout << "13. DFS Traversal (Iterative)" << endl;
        cout << "14. DFS Traversal (Recursive)" << endl;
        cout << "15. Display List" << endl;
        cout << "16. Check Path Between Two Vertices" << endl;
        cout << "17. Check Specific Vertices Connected" << endl;
        cout << "18. Graph Connected or Not" << endl;
        cout << "19. Is Cyclic" << endl;
        cout << "20. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter vertex data: ";
                cin >> n;
                addVertex(n);
                cout << "Vertex added successfully!" << endl;
                break;

            case 2:
                cout << "Enter source and destination: ";
                cin >> src >> dest;
                addUndirectedEdge(src, dest);
                cout << "Undirected edge added successfully!" << endl;
                break;

            case 3:
                cout << "Enter source and destination: ";
                cin >> src >> dest;
                addDirectedEdge(src, dest);
                cout << "Directed edge added successfully!" << endl;
                break;

            case 4:
                cout << "Enter vertex: ";
                cin >> n;
                cout << "Degree of vertex " << n << " is: " << getDegree(n) << endl;
                break;
             
            case 5:
               cout << "Enter vertex: ";
               cin >> n;
               cout << "InDegree of vertex " << n << " is: " << getInDegree(n) << endl;
               break;
               
            case 6:
               cout << "Enter vertex: ";
               cin >> n;
               cout << "OutDegree of vertex " << n << " is: " << getOutDegree(n) << endl;
               break;      

            case 7:
                cout << "Total Vertices: " << getVertices() << endl;
                cout << "Total Edges: " << getEdges() << endl;
                break;

            case 8:
                displayVertices();
                break;

            case 9:
                cout << "Enter vertex to search: ";
                cin >> n;
                v1 = searchVertex(n);
                if (v1 != NULL)
                    cout << "Vertex " << n << " found!" << endl;
                else
                    cout << "Vertex " << n << " not found!" << endl;
                break;

            case 10:
                cout << "Enter vertex to find neighbours: ";
                cin >> n;
                v1 = findVertex(n);
                if (v1 != NULL) {
                    neighbourCount = findNeighbours(v1, neighbours, 100);
                    if (neighbourCount > 0) {
                        cout << "Neighbours of " << n << ": ";
                        for (int i = 0; i < neighbourCount; i++) {
                            cout << neighbours[i]->data << " ";
                        }
                        cout << endl;
                    } else {
                        cout << "No neighbours found!" << endl;
                    }
                } else {
                    cout << "Vertex not found!" << endl;
                }
                break;

            case 11:
                cout << "Enter two vertices to check adjacency: ";
                cin >> src >> dest;
                v1 = findVertex(src);
                v2 = findVertex(dest);
                if (v1 != NULL && v2 != NULL) {
                    if (isAdjacent(v1, v2))
                        cout << src << " and " << dest << " are adjacent!" << endl;
                    else
                        cout << src << " and " << dest << " are NOT adjacent!" << endl;
                } else {
                    cout << "One or both vertices not found!" << endl;
                }
                break;

            case 12:
                cout << "Enter starting vertex for BFS: ";
                cin >> n;
                BFS(n);
                break;

            case 13:
                cout << "Enter starting vertex for DFS (Iterative): ";
                cin >> n;
                DFS_iterative(n);
                break;

            case 14:
                cout << "Enter starting vertex for DFS (Recursive): ";
                cin >> n;
                DFS_recursive(n);
                break;

            case 15:
                displayList();
                break;

            case 16:
               cout << "Enter source and destination: ";
               cin >> src >> dest;
               v1 = findVertex(src);
               v2 = findVertex(dest);
               if (v1 != NULL && v2 != NULL) {
                   if (findPath(v1, v2))
                       cout << "Path exists from " << src << " to " << dest << endl;
                   else
                       cout << "No path exists from " << src << " to " << dest << endl;
               } else {
                   cout << "One or both vertices not found!" << endl;
               }
               break;

           case 17:
               cout << "Enter two vertices to check connection: ";
               cin >> src >> dest;
               v1 = findVertex(src);
               v2 = findVertex(dest);
               if (v1 != NULL && v2 != NULL) {
                   if (isConnected(v1, v2))
                       cout << src << " and " << dest << " are connected!" << endl;
                   else
                       cout << src << " and " << dest << " are NOT connected!" << endl;
               } else {
                   cout << "One or both vertices not found!" << endl;
               }
               break;

           case 18:
              if (isGraphConnected())
               {
                 cout << "Graph is Connected." << endl;
               }
            else
                {
                    cout << "Graph is Disconnected." << endl;
                }
             break;

             case 19:
              if (isCyclic())
             {
                cout << "Graph contains cycle." << endl;
             }
           else
              {
                cout << "Graph does NOT contain cycle." << endl;
              }
            break;

            case 20:
                cout << "Exiting..." << endl;
                return 0;

            default:
                cout << "Invalid choice! Try again." << endl;
        }
    }

    return 0;
}