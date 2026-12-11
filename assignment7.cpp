#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

void dfsMatrixUtil(int u, const vector<vector<int>>& adjMatrix, vector<bool>& visited, const vector<string>& labels) {
    visited[u] = true;
    cout << labels[u] << " ";

    int n = static_cast<int>(adjMatrix.size());
    for (int v = 0; v < n; ++v) {
        if (adjMatrix[u][v] == 1 && !visited[v]) {
            dfsMatrixUtil(v, adjMatrix, visited, labels);
        }
    }
}

void dfsMatrix(int start, const vector<vector<int>>& adjMatrix, const vector<string>& labels) {
    vector<bool> visited(adjMatrix.size(), false);
    cout << "DFS traversal (Adjacency Matrix) starting from " << labels[start] << ": ";
    dfsMatrixUtil(start, adjMatrix, visited, labels);
    cout << "\n";
}

void bfsList(int start, const vector<vector<int>>& adjList, const vector<string>& labels) {
    int n = static_cast<int>(adjList.size());
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS traversal (Adjacency List) starting from " << labels[start] << ": ";
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << labels[u] << " ";

        for (int v : adjList[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << "\n";
}

int main() {
    int V, E;
    cout << "Enter number of locations (vertices): ";
    cin >> V;

    vector<string> labels(V);
    cout << "Enter location names (e.g., A B C D):\n";
    for (int i = 0; i < V; ++i) {
        cin >> labels[i];
    }

    vector<vector<int>> adjMatrix(V, vector<int>(V, 0));
    vector<vector<int>> adjList(V);

    cout << "Enter number of routes (edges): ";
    cin >> E;
    cout << "Enter directed edges as 'u v' (0-based indices 0 to " << V - 1 << "):\n";
    for (int i = 0; i < E; ++i) {
        int u, v;
        cin >> u >> v;
        if (u >= 0 && u < V && v >= 0 && v < V) {
            adjMatrix[u][v] = 1;
            adjList[u].push_back(v);
        }
    }

    int startNode;
    cout << "Enter starting location index (0 to " << V - 1 << "): ";
    cin >> startNode;

    if (startNode >= 0 && startNode < V) {
        dfsMatrix(startNode, adjMatrix, labels);
        bfsList(startNode, adjList, labels);
    } else {
        cout << "Invalid start node.\n";
    }

    return 0;
}
