#include <iostream>
using namespace std;

struct AdjNode {
    int vertex;
    int edgeId;
    AdjNode* next;
};

struct QueueNode {
    int value;
    QueueNode* next;
};

struct StackNode {
    int value;
    StackNode* next;
};

void addNeighbor(AdjNode*& head, int vertex, int edgeId) {
    AdjNode* node = new AdjNode;
    node->vertex = vertex;
    node->edgeId = edgeId;
    node->next = NULL;

    if (head == NULL) {
        head = node;
        return;
    }

    AdjNode* current = head;
    while (current->next != NULL)
        current = current->next;

    current->next = node;
}

// Hand-built linked queue used by BFS.
void enqueue(QueueNode*& front, QueueNode*& back, int value) {
    QueueNode* node = new QueueNode;
    node->value = value;
    node->next = NULL;

    if (back == NULL) {
        front = back = node;
    } else {
        back->next = node;
        back = node;
    }
}

bool dequeue(QueueNode*& front, QueueNode*& back, int& value) {
    if (front == NULL)
        return false;

    QueueNode* oldFront = front;
    value = oldFront->value;
    front = front->next;

    if (front == NULL)
        back = NULL;

    delete oldFront;
    return true;
}

// Hand-built linked stack used by DFS.
void push(StackNode*& top, int value) {
    StackNode* node = new StackNode;
    node->value = value;
    node->next = top;
    top = node;
}

bool pop(StackNode*& top, int& value) {
    if (top == NULL)
        return false;

    StackNode* oldTop = top;
    value = oldTop->value;
    top = top->next;

    delete oldTop;
    return true;
}

void breadthFirstSearch(AdjNode** graph, int numberOfVertices, int start) {
    bool* visited = new bool[numberOfVertices];

    for (int i = 0; i < numberOfVertices; i++)
        visited[i] = false;

    QueueNode* front = NULL;
    QueueNode* back = NULL;

    visited[start] = true;
    enqueue(front, back, start);

    cout << "BFS order: ";

    int currentVertex;
    while (dequeue(front, back, currentVertex)) {
        cout << currentVertex << " ";

        for (AdjNode* edge = graph[currentVertex]; edge != NULL; edge = edge->next) {
            if (!visited[edge->vertex]) {
                visited[edge->vertex] = true;
                enqueue(front, back, edge->vertex);
            }
        }
    }

    cout << endl;
    delete[] visited;
}

void depthFirstSearch(AdjNode** graph, int numberOfVertices, int start) {
    bool* visited = new bool[numberOfVertices];

    for (int i = 0; i < numberOfVertices; i++)
        visited[i] = false;

    StackNode* top = NULL;
    push(top, start);

    cout << "DFS order: ";

    int currentVertex;
    while (pop(top, currentVertex)) {
        if (visited[currentVertex])
            continue;

        visited[currentVertex] = true;
        cout << currentVertex << " ";

        for (AdjNode* edge = graph[currentVertex]; edge != NULL; edge = edge->next) {
            if (!visited[edge->vertex])
                push(top, edge->vertex);
        }
    }

    cout << endl;
    delete[] visited;
}

// DFS cycle check uses edge IDs so parallel edges are handled correctly.
bool cycleDfs(AdjNode** graph, bool* visited, int vertex, int parentEdgeId) {
    visited[vertex] = true;

    for (AdjNode* edge = graph[vertex]; edge != NULL; edge = edge->next) {
        if (!visited[edge->vertex]) {
            if (cycleDfs(graph, visited, edge->vertex, edge->edgeId))
                return true;
        } else if (edge->edgeId != parentEdgeId) {
            return true;
        }
    }

    return false;
}

bool containsCycle(AdjNode** graph, int numberOfVertices) {
    bool* visited = new bool[numberOfVertices];

    for (int i = 0; i < numberOfVertices; i++)
        visited[i] = false;

    // Check every component, including ones unreachable from the chosen start.
    for (int i = 0; i < numberOfVertices; i++) {
        if (!visited[i] && cycleDfs(graph, visited, i, -1)) {
            delete[] visited;
            return true;
        }
    }

    delete[] visited;
    return false;
}

void printGraph(AdjNode** graph, int numberOfVertices) {
    cout << "\nAdjacency list:\n";

    for (int i = 0; i < numberOfVertices; i++) {
        cout << i << ": ";

        for (AdjNode* edge = graph[i]; edge != NULL; edge = edge->next)
            cout << edge->vertex << " ";

        cout << endl;
    }
}

void freeGraph(AdjNode** graph, int numberOfVertices) {
    for (int i = 0; i < numberOfVertices; i++) {
        AdjNode* current = graph[i];

        while (current != NULL) {
            AdjNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    delete[] graph;
}

int main() {
    int numberOfVertices, numberOfEdges;

    cout << "Enter number of vertices and edges: ";
    cin >> numberOfVertices >> numberOfEdges;

    if (numberOfVertices <= 0 || numberOfEdges < 0) {
        cout << "Invalid graph size.\n";
        return 0;
    }

    AdjNode** graph = new AdjNode*[numberOfVertices];

    for (int i = 0; i < numberOfVertices; i++)
        graph[i] = NULL;

    for (int i = 0; i < numberOfEdges; i++) {
        int first, second;

        cout << "Enter edge " << i + 1 << " (two vertices): ";
        cin >> first >> second;

        if (first < 0 || first >= numberOfVertices ||
            second < 0 || second >= numberOfVertices) {
            cout << "Invalid vertex. Enter this edge again.\n";
            i--;
            continue;
        }

        // Add both directions because the graph is undirected.
        addNeighbor(graph[first], second, i);
        addNeighbor(graph[second], first, i);
    }

    printGraph(graph, numberOfVertices);

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= numberOfVertices) {
        cout << "Invalid starting vertex.\n";
        freeGraph(graph, numberOfVertices);
        return 0;
    }

    breadthFirstSearch(graph, numberOfVertices, start);
    depthFirstSearch(graph, numberOfVertices, start);

    if (containsCycle(graph, numberOfVertices))
        cout << "Cycle Detected in Graph\n";
    else
        cout << "No Cycle Found in Graph\n";

    freeGraph(graph, numberOfVertices);
    return 0;
}