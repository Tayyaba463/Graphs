#include <iostream>
#include <queue>
#include <stack>  // Added for iterative DFS
using namespace std;

#define MAX 100  // Maximum vertices

int matrix[MAX][MAX];  // Adjacency matrix
int vertices[MAX];     // Store vertex values
int vertexCount = 0;   // Number of vertices

// Find index of vertex
int findIndex(int value)
{
    for (int i = 0; i < vertexCount; i++)
    {
        if (vertices[i] == value)
            return i;
    }
    return -1;
}

// Add vertex
void addVertex(int value)
{
    if (vertexCount >= MAX)
    {
        cout << "Graph is full!" << endl;
        return;
    }
    
    // Check if already exists
    if (findIndex(value) != -1)
    {
        cout << "Vertex already exists!" << endl;
        return;
    }
    
    vertices[vertexCount] = value;
    vertexCount++;
    cout << "Vertex " << value << " added!" << endl;
}

// Add undirected edge
void addUndirectedEdge(int src, int dest)
{
    int i = findIndex(src);
    int j = findIndex(dest);
    
    if (i == -1 || j == -1)
    {
        cout << "Vertex not found!" << endl;
        return;
    }
    
    matrix[i][j] = 1;
    matrix[j][i] = 1;
    cout << "Edge added between " << src << " and " << dest << endl;
}

// Add directed edge
void addDirectedEdge(int src, int dest)
{
    int i = findIndex(src);
    int j = findIndex(dest);
    
    if (i == -1 || j == -1)
    {
        cout << "Vertex not found!" << endl;
        return;
    }
    
    matrix[i][j] = 1;
    cout << "Directed edge added from " << src << " to " << dest << endl;
}

// Display matrix
void displayMatrix()
{
    cout << "\nAdjacency Matrix:\n   ";
    for (int i = 0; i < vertexCount; i++)
        cout << vertices[i] << " ";
    cout << endl;
    
    for (int i = 0; i < vertexCount; i++)
    {
        cout << vertices[i] << "  ";
        for (int j = 0; j < vertexCount; j++)
            cout << matrix[i][j] << " ";
        cout << endl;
    }
}

// Display vertices
void displayVertices()
{
    cout << "Vertices: ";
    for (int i = 0; i < vertexCount; i++)
        cout << vertices[i] << " ";
    cout << endl;
}

// Get degree of vertex
int getDegree(int value)
{
    int idx = findIndex(value);
    if (idx == -1)
    {
        cout << "Vertex not found!" << endl;
        return -1;
    }
    
    int degree = 0;
    for (int i = 0; i < vertexCount; i++)
    {
        if (matrix[idx][i] == 1)
            degree++;
    }
    return degree;
}

// Get in-degree (for directed graph)
int getInDegree(int value)
{
    int idx = findIndex(value);
    if (idx == -1)
    {
        cout << "Vertex not found!" << endl;
        return -1;
    }
    
    int inDegree = 0;
    for (int i = 0; i < vertexCount; i++)
    {
        if (matrix[i][idx] == 1)
            inDegree++;
    }
    return inDegree;
}

// Get out-degree
int getOutDegree(int value)
{
    int idx = findIndex(value);
    if (idx == -1)
    {
        cout << "Vertex not found!" << endl;
        return -1;
    }
    
    int outDegree = 0;
    for (int i = 0; i < vertexCount; i++)
    {
        if (matrix[idx][i] == 1)
            outDegree++;
    }
    return outDegree;
}

// Check if adjacent
bool isAdjacent(int v1, int v2)
{
    int i = findIndex(v1);
    int j = findIndex(v2);
    
    if (i == -1 || j == -1)
        return false;
    
    return matrix[i][j] == 1;
}

// Find neighbours
void findNeighbours(int value)
{
    int idx = findIndex(value);
    if (idx == -1)
    {
        cout << "Vertex not found!" << endl;
        return;
    }
    
    cout << "Neighbours of " << value << ": ";
    bool found = false;
    for (int i = 0; i < vertexCount; i++)
    {
        if (matrix[idx][i] == 1)
        {
            cout << vertices[i] << " ";
            found = true;
        }
    }
    
    if (!found)
        cout << "No neighbours";
    cout << endl;
}

// Search vertex
bool searchVertex(int value)
{
    return findIndex(value) != -1;
}

// ==================== DFS IMPLEMENTATIONS ====================

// Iterative DFS using stack
void DFS_iterative(int start)
{
    int startIdx = findIndex(start);
    if (startIdx == -1)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }
    
    bool visited[MAX] = {false};
    stack<int> s;
    
    s.push(startIdx);
    
    cout << "DFS Traversal (Iterative): ";
    
    while (!s.empty())
    {
        int curr = s.top();
        s.pop();
        
        // If already visited, skip
        if (visited[curr])
            continue;
        
        visited[curr] = true;
        cout << vertices[curr] << " ";
        
        // Push all unvisited neighbours (in reverse order for consistency)
        for (int i = vertexCount - 1; i >= 0; i--)
        {
            if (matrix[curr][i] == 1 && !visited[i])
            {
                s.push(i);
            }
        }
    }
    cout << endl;
}

// Recursive DFS helper function
void DFS_recursive_helper(int curr, bool visited[])
{
    visited[curr] = true;
    cout << vertices[curr] << " ";
    
    for (int i = 0; i < vertexCount; i++)
    {
        if (matrix[curr][i] == 1 && !visited[i])
        {
            DFS_recursive_helper(i, visited);
        }
    }
}

// Recursive DFS (wrapper)
void DFS_recursive(int start)
{
    int startIdx = findIndex(start);
    if (startIdx == -1)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }
    
    bool visited[MAX] = {false};
    
    cout << "DFS Traversal (Recursive): ";
    DFS_recursive_helper(startIdx, visited);
    cout << endl;
}

// =============================================================

// BFS traversal
void BFS(int start)
{
    int startIdx = findIndex(start);
    if (startIdx == -1)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }
    
    bool visited[MAX] = {false};
    queue<int> q;
    
    visited[startIdx] = true;
    q.push(startIdx);
    
    cout << "BFS Traversal: ";
    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        cout << vertices[curr] << " ";
        
        for (int i = 0; i < vertexCount; i++)
        {
            if (matrix[curr][i] == 1 && !visited[i])
            {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    cout << endl;
}

// Check if path exists
bool hasPath(int src, int dest)
{
    int srcIdx = findIndex(src);
    int destIdx = findIndex(dest);
    
    if (srcIdx == -1 || destIdx == -1)
        return false;
    
    if (srcIdx == destIdx)
        return true;
    
    bool visited[MAX] = {false};
    queue<int> q;
    
    visited[srcIdx] = true;
    q.push(srcIdx);
    
    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        
        for (int i = 0; i < vertexCount; i++)
        {
            if (matrix[curr][i] == 1 && !visited[i])
            {
                if (i == destIdx)
                    return true;
                visited[i] = true;
                q.push(i);
            }
        }
    }
    return false;
}

// Check if graph is connected
bool isGraphConnected()
{
    if (vertexCount == 0)
        return true;
    
    bool visited[MAX] = {false};
    queue<int> q;
    
    visited[0] = true;
    q.push(0);
    
    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        
        for (int i = 0; i < vertexCount; i++)
        {
            if (matrix[curr][i] == 1 && !visited[i])
            {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    
    for (int i = 0; i < vertexCount; i++)
    {
        if (!visited[i])
            return false;
    }
    return true;
}

// Check if graph has cycle (using DFS)
bool hasCycleDFS(int curr, int parent, bool visited[])
{
    visited[curr] = true;
    
    for (int i = 0; i < vertexCount; i++)
    {
        if (matrix[curr][i] == 1)
        {
            if (!visited[i])
            {
                if (hasCycleDFS(i, curr, visited))
                    return true;
            }
            else if (i != parent)
            {
                return true;  // Cycle found
            }
        }
    }
    return false;
}

bool hasCycle()
{
    bool visited[MAX] = {false};
    
    for (int i = 0; i < vertexCount; i++)
    {
        if (!visited[i])
        {
            if (hasCycleDFS(i, -1, visited))
                return true;
        }
    }
    return false;
}

// Remove edge
void removeEdge(int src, int dest)
{
    int i = findIndex(src);
    int j = findIndex(dest);
    
    if (i == -1 || j == -1)
    {
        cout << "Vertex not found!" << endl;
        return;
    }
    
    matrix[i][j] = 0;
    matrix[j][i] = 0;
    cout << "Edge removed between " << src << " and " << dest << endl;
}

// Remove vertex
void removeVertex(int value)
{
    int idx = findIndex(value);
    if (idx == -1)
    {
        cout << "Vertex not found!" << endl;
        return;
    }
    
    // Remove all edges
    for (int i = 0; i < vertexCount; i++)
    {
        matrix[i][idx] = 0;
        matrix[idx][i] = 0;
    }
    
    // Shift vertices left
    for (int i = idx; i < vertexCount - 1; i++)
    {
        vertices[i] = vertices[i + 1];
        for (int j = 0; j < vertexCount; j++)
        {
            matrix[i][j] = matrix[i + 1][j];
            matrix[j][i] = matrix[j][i + 1];
        }
    }
    
    vertexCount--;
    cout << "Vertex " << value << " removed!" << endl;
}

// Initialize matrix
void initialize()
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            matrix[i][j] = 0;
        }
        vertices[i] = -1;
    }
    vertexCount = 0;
}

int main()
{
    initialize();
    int choice, src, dest, value;
    
    while (true)
    {
        cout << "\n=====================================" << endl;
        cout << "ADJACENCY MATRIX GRAPH" << endl;
        cout << "=====================================" << endl;
        cout << "1. Add Vertex" << endl;
        cout << "2. Add Undirected Edge" << endl;
        cout << "3. Add Directed Edge" << endl;
        cout << "4. Remove Vertex" << endl;
        cout << "5. Remove Edge" << endl;
        cout << "6. Get Degree" << endl;
        cout << "7. Get In-Degree" << endl;
        cout << "8. Get Out-Degree" << endl;
        cout << "9. Check Adjacent" << endl;
        cout << "10. Find Neighbours" << endl;
        cout << "11. Search Vertex" << endl;
        cout << "12. BFS Traversal" << endl;
        cout << "13. DFS Traversal (Iterative)" << endl;
        cout << "14. DFS Traversal (Recursive)" << endl;
        cout << "15. Check Path Between Vertices" << endl;
        cout << "16. Check if Graph is Connected" << endl;
        cout << "17. Check if Graph has Cycle" << endl;
        cout << "18. Display Adjacency Matrix" << endl;
        cout << "19. Display All Vertices" << endl;
        cout << "20. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice)
        {
            case 1:
                cout << "Enter vertex value: ";
                cin >> value;
                addVertex(value);
                break;
                
            case 2:
                cout << "Enter source and destination: ";
                cin >> src >> dest;
                addUndirectedEdge(src, dest);
                break;
                
            case 3:
                cout << "Enter source and destination: ";
                cin >> src >> dest;
                addDirectedEdge(src, dest);
                break;
                
            case 4:
                cout << "Enter vertex to remove: ";
                cin >> value;
                removeVertex(value);
                break;
                
            case 5:
                cout << "Enter source and destination: ";
                cin >> src >> dest;
                removeEdge(src, dest);
                break;
                
            case 6:
                cout << "Enter vertex: ";
                cin >> value;
                cout << "Degree: " << getDegree(value) << endl;
                break;
                
            case 7:
                cout << "Enter vertex: ";
                cin >> value;
                cout << "In-Degree: " << getInDegree(value) << endl;
                break;
                
            case 8:
                cout << "Enter vertex: ";
                cin >> value;
                cout << "Out-Degree: " << getOutDegree(value) << endl;
                break;
                
            case 9:
                cout << "Enter two vertices: ";
                cin >> src >> dest;
                if (isAdjacent(src, dest))
                    cout << src << " and " << dest << " are adjacent!" << endl;
                else
                    cout << src << " and " << dest << " are NOT adjacent!" << endl;
                break;
                
            case 10:
                cout << "Enter vertex: ";
                cin >> value;
                findNeighbours(value);
                break;
                
            case 11:
                cout << "Enter vertex to search: ";
                cin >> value;
                if (searchVertex(value))
                    cout << "Vertex " << value << " found!" << endl;
                else
                    cout << "Vertex " << value << " not found!" << endl;
                break;
                
            case 12:
                cout << "Enter starting vertex: ";
                cin >> value;
                BFS(value);
                break;
                
            case 13:
                cout << "Enter starting vertex for DFS (Iterative): ";
                cin >> value;
                DFS_iterative(value);
                break;
                
            case 14:
                cout << "Enter starting vertex for DFS (Recursive): ";
                cin >> value;
                DFS_recursive(value);
                break;
                
            case 15:
                cout << "Enter source and destination: ";
                cin >> src >> dest;
                if (hasPath(src, dest))
                    cout << "Path exists from " << src << " to " << dest << endl;
                else
                    cout << "No path exists!" << endl;
                break;
                
            case 16:
                if (isGraphConnected())
                    cout << "Graph is Connected!" << endl;
                else
                    cout << "Graph is Disconnected!" << endl;
                break;
                
            case 17:
                if (hasCycle())
                    cout << "Graph contains cycle!" << endl;
                else
                    cout << "Graph does NOT contain cycle!" << endl;
                break;
                
            case 18:
                displayMatrix();
                break;
                
            case 19:
                displayVertices();
                break;
                
            case 20:
                cout << "Exiting..." << endl;
                return 0;
                
            default:
                cout << "Invalid choice!" << endl;
        }
    }
    
    return 0;
}