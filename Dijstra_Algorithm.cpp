#include <iostream>
#include <climits>
#include <queue>
#include <utility>
using namespace std;

// Node structure for adjacency list
struct Node {
    int vertex;
    int weight;
    Node* next;
};

// Structure to store graph using linked list of vertices
struct VertexNode {
    int vertex;
    Node* head;          // Head of adjacency list for this vertex
    VertexNode* next;    // Next vertex in graph
};

// Structure for distance list
struct DistanceNode {
    int vertex;
    int distance;
    DistanceNode* next;
};

// Global graph head
VertexNode* graphHead = NULL;

// Function to check if vertex exists in graph
bool vertexExists(int vertex) {
    VertexNode* current = graphHead;
    while (current != NULL) {
        if (current->vertex == vertex) {
            return true;
        }
        current = current->next;
    }
    return false;
}

// Function to add vertex to graph
void addVertex(int vertex) {
    if (vertexExists(vertex)) {
        return;
    }
    
    VertexNode* newVertex = new VertexNode();
    newVertex->vertex = vertex;
    newVertex->head = NULL;
    newVertex->next = graphHead;
    graphHead = newVertex;
}

// Function to find vertex node in graph
VertexNode* findVertex(int vertex) {
    VertexNode* current = graphHead;
    while (current != NULL) {
        if (current->vertex == vertex) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Function to create a new adjacency node
Node* createNode(int vertex, int weight) {
    Node* temp = new Node();
    temp->vertex = vertex;
    temp->weight = weight;
    temp->next = NULL;
    return temp;
}

// Function to add edge in adjacency list
void addEdge(int source, int destination, int weight) {
    // Add vertices if they don't exist
    addVertex(source);
    addVertex(destination);
    
    // Find source vertex node
    VertexNode* sourceVertex = findVertex(source);
    VertexNode* destVertex = findVertex(destination);
    
    if (sourceVertex == NULL || destVertex == NULL) {
        return;
    }
    
    // Add edge from source to destination
    Node* temp = createNode(destination, weight);
    temp->next = sourceVertex->head;
    sourceVertex->head = temp;
    
    // Add edge from destination to source (undirected graph)
    temp = createNode(source, weight);
    temp->next = destVertex->head;
    destVertex->head = temp;
}

// Function to get distance from distance list
int getDistance(DistanceNode* distanceList, int vertex) {
    DistanceNode* current = distanceList;
    while (current != NULL) {
        if (current->vertex == vertex) {
            return current->distance;
        }
        current = current->next;
    }
    return INT_MAX;
}

// Function to update distance in distance list
void updateDistanceList(DistanceNode** distanceList, int vertex, int newDistance) {
    DistanceNode* current = *distanceList;
    DistanceNode* prev = NULL;
    
    // Find the node with given vertex
    while (current != NULL) {
        if (current->vertex == vertex) {
            break;
        }
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        // Create new distance node
        DistanceNode* newNode = new DistanceNode();
        newNode->vertex = vertex;
        newNode->distance = newDistance;
        newNode->next = *distanceList;
        *distanceList = newNode;
    } else {
        // Update existing distance
        current->distance = newDistance;
    }
}

// Function to count vertices
int countVertices() {
    int count = 0;
    VertexNode* current = graphHead;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// Dijkstra's algorithm using built-in priority queue
void dijkstraAlgo(int source) {
    // Check if source exists
    if (!vertexExists(source)) {
        cout << "Source vertex does not exist!\n";
        return;
    }
    
    // Distance list using linked list
    DistanceNode* distanceList = NULL;
    
    // Initialize distances
    VertexNode* currentVertex = graphHead;
    while (currentVertex != NULL) {
        if (currentVertex->vertex == source) {
            updateDistanceList(&distanceList, source, 0);
        } else {
            updateDistanceList(&distanceList, currentVertex->vertex, INT_MAX);
        }
        currentVertex = currentVertex->next;
    }
    
    // Using built-in priority queue (min-heap)
    // pair<distance, vertex>
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    // Push source vertex
    pq.push(make_pair(0, source));
    
    // Process vertices until queue is empty
    while (!pq.empty()) {
        // Extract minimum distance vertex
        pair<int, int> top = pq.top();
        pq.pop();
        
        int u = top.second;
        int distU = top.first;
        
        // If this is not the current distance, skip
        int currentDistU = getDistance(distanceList, u);
        if (distU != currentDistU) {
            continue;
        }
        
        // Traverse all adjacent vertices
        VertexNode* uVertex = findVertex(u);
        if (uVertex == NULL) {
            continue;
        }
        
        Node* temp = uVertex->head;
        while (temp != NULL) {
            int v = temp->vertex;
            int weight = temp->weight;
            
            // Get current distance of v
            int distV = getDistance(distanceList, v);
            
            // If distance can be improved
            if (distU != INT_MAX && distU + weight < distV) {
                int newDist = distU + weight;
                updateDistanceList(&distanceList, v, newDist);
                
                // Push updated distance to priority queue
                pq.push(make_pair(newDist, v));
            }
            
            temp = temp->next;
        }
    }
    
    // Display results by traversing distance list
    cout << "\nShortest Distance From Source Vertex " << source << "\n\n";
    
    // Traverse all vertices and display distances
    currentVertex = graphHead;
    while (currentVertex != NULL) {
        int vertex = currentVertex->vertex;
        int dist = getDistance(distanceList, vertex);
        
        if (dist == INT_MAX)
            cout << vertex << " : INF" << endl;
        else
            cout << vertex << " : " << dist << endl;
        
        currentVertex = currentVertex->next;
    }
    
    // Clean up distance list
    while (distanceList != NULL) {
        DistanceNode* temp = distanceList;
        distanceList = distanceList->next;
        delete temp;
    }
}

// Function to display all vertices and their adjacency lists
void displayGraph() {
    cout << "\n===== GRAPH STRUCTURE =====\n";
    VertexNode* current = graphHead;
    while (current != NULL) {
        cout << "Vertex " << current->vertex << " -> ";
        Node* adj = current->head;
        if (adj == NULL) {
            cout << "No edges";
        }
        while (adj != NULL) {
            cout << "(" << adj->vertex << "," << adj->weight << ") ";
            adj = adj->next;
        }
        cout << endl;
        current = current->next;
    }
}

// Function to delete entire graph
void deleteGraph() {
    while (graphHead != NULL) {
        // Delete all adjacency nodes
        while (graphHead->head != NULL) {
            Node* temp = graphHead->head;
            graphHead->head = graphHead->head->next;
            delete temp;
        }
        
        // Delete vertex node
        VertexNode* temp = graphHead;
        graphHead = graphHead->next;
        delete temp;
    }
}

int main() {
    int choice;
    int source, destination, weight;
    
    // No initialization needed - graph is empty initially
    
    while (true) {
        cout << "\n===== GRAPH MENU =====\n";
        cout << "1. Show Number of Vertices\n";
        cout << "2. Add Edge\n";
        cout << "3. Run Dijkstra Algorithm\n";
        cout << "4. Display Graph\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int count = countVertices();
                cout << "Total Vertices = " << count << endl;
                break;
            }
                
            case 2: {
                cout << "Enter Source Destination Weight: ";
                cin >> source >> destination >> weight;
                
                if (source >= 0 && destination >= 0) {
                    addEdge(source, destination, weight);
                    cout << "Edge Added Successfully.\n";
                } else {
                    cout << "Invalid Vertex.\n";
                }
                break;
            }
                
            case 3: {
                cout << "Enter Source Vertex: ";
                cin >> source;
                
                if (source >= 0) {
                    dijkstraAlgo(source);
                } else {
                    cout << "Invalid Source Vertex.\n";
                }
                break;
            }
                
            case 4:
                displayGraph();
                break;
                
            case 5:
                cout << "Program Exited Successfully.\n";
                deleteGraph(); // Clean up memory
                return 0;
                
            default:
                cout << "Invalid Choice.\n";
        }
    }
    
    return 0;
}