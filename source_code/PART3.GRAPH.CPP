
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>
using namespace std;

const int V = 7;

string locations[V] = {
    "Ayub Medical College",
    "COMSATS University",
    "Mandian",
    "Supply Bazaar",
    "Fawara Chowk",
    "Nawanshehr",
    "Thandiani Road"
};

struct Edge {
    int destination;
    int weight;
};

vector<Edge> graph[V];

void addRoad(int u, int v, int weight) {
    graph[u].push_back({v, weight});
    graph[v].push_back({u, weight});
}

vector<int> getSortedNeighbors(int u) {
    vector<int> neighbors;

    for (const Edge &edge : graph[u]) {
        neighbors.push_back(edge.destination);
    }

    sort(neighbors.begin(), neighbors.end(),
         [](int a, int b) {
             return locations[a] < locations[b];
         });

    return neighbors;
}

void displayGraph() {
    cout << "\nWEIGHTED ADJACENCY LIST\n";

    for (int i = 0; i < V; i++) {
        cout << locations[i] << " -> ";

        for (const Edge &edge : graph[i]) {
            cout << locations[edge.destination]
                 << " (" << edge.weight << " km), ";
        }

        cout << endl;
    }
}

void BFS(int start) {
    bool visited[V] = {false};
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "\nBFS Traversal:\n";

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        cout << locations[current] << " -> ";

        vector<int> neighbors = getSortedNeighbors(current);

        for (int next : neighbors) {
            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }

    cout << "END\n";
}

void DFSUtil(int current, bool visited[]) {
    visited[current] = true;
    cout << locations[current] << " -> ";

    vector<int> neighbors = getSortedNeighbors(current);

    for (int next : neighbors) {
        if (!visited[next]) {
            DFSUtil(next, visited);
        }
    }
}

void DFS(int start) {
    bool visited[V] = {false};

    cout << "\nDFS Traversal:\n";
    DFSUtil(start, visited);
    cout << "END\n";
}

int main() {
    cout << "====================================\n";
    cout << "       GRAPH TRAVERSAL PROJECT\n";
    cout << "====================================\n";
    cout << "Name: Maryam Gillani\n";
    cout << "Roll Number: F24-0683\n";
    cout << "====================================\n";

    addRoad(0, 1, 4);
    addRoad(0, 2, 3);
    addRoad(1, 2, 2);
    addRoad(1, 3, 6);
    addRoad(2, 3, 5);
    addRoad(2, 4, 7);
    addRoad(3, 4, 2);
    addRoad(3, 5, 8);
    addRoad(4, 5, 3);
    addRoad(4, 6, 6);
    addRoad(5, 6, 4);

    int start = 6;

    displayGraph();
    BFS(start);
    DFS(start);

    return 0;
}
