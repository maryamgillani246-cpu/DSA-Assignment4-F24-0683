
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
using namespace std;

const int V = 7;
const int INF = INT_MAX;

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

struct HeapNode {
    int vertex;
    int distance;
};

class MinHeap {
private:
    HeapNode heap[1000];
    int size;

public:
    MinHeap() {
        size = 0;
    }

    bool empty() {
        return size == 0;
    }

    void push(int vertex, int distance) {
        if (size == 1000) return;

        int i = size++;
        heap[i] = {vertex, distance};

        while (i > 0) {
            int parent = (i - 1) / 2;

            if (heap[parent].distance <= heap[i].distance)
                break;

            swap(heap[parent], heap[i]);
            i = parent;
        }
    }

    HeapNode pop() {
        HeapNode result = heap[0];
        heap[0] = heap[--size];

        int i = 0;

        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < size &&
                heap[left].distance < heap[smallest].distance)
                smallest = left;

            if (right < size &&
                heap[right].distance < heap[smallest].distance)
                smallest = right;

            if (smallest == i)
                break;

            swap(heap[i], heap[smallest]);
            i = smallest;
        }

        return result;
    }
};

vector<Edge> graph[V];

void addRoad(int u, int v, int weight) {
    graph[u].push_back({v, weight});
    graph[v].push_back({u, weight});
}

void dijkstra(int start, int destination) {
    int distance[V];
    int parent[V];
    bool visited[V] = {false};

    for (int i = 0; i < V; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    MinHeap minHeap;

    distance[start] = 0;
    minHeap.push(start, 0);

    cout << "\nDIJKSTRA'S ALGORITHM\n";
    cout << "Starting Location: " << locations[start] << endl;
    cout << "Destination: " << locations[destination] << endl;

    while (!minHeap.empty()) {
        HeapNode current = minHeap.pop();
        int u = current.vertex;

        if (visited[u])
            continue;

        visited[u] = true;

        cout << "\nSelected: " << locations[u]
             << " | Distance: " << distance[u] << " km";

        for (const Edge &edge : graph[u]) {
            int v = edge.destination;
            int weight = edge.weight;

            if (!visited[v] &&
                distance[u] + weight < distance[v]) {

                distance[v] = distance[u] + weight;
                parent[v] = u;

                minHeap.push(v, distance[v]);

                cout << "\nUpdated: " << locations[v]
                     << " = " << distance[v] << " km";
            }
        }
    }

    cout << "\n\nSHORTEST DISTANCE TABLE\n";

    for (int i = 0; i < V; i++) {
        cout << locations[i] << " : ";

        if (distance[i] == INF)
            cout << "Unreachable";
        else
            cout << distance[i] << " km";

        cout << endl;
    }

    if (distance[destination] == INF) {
        cout << "\nNo path exists.\n";
        return;
    }

    vector<int> path;

    for (int v = destination; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    cout << "\nSHORTEST PATH:\n";

    for (int i = 0; i < (int)path.size(); i++) {
        cout << locations[path[i]];

        if (i != (int)path.size() - 1)
            cout << " -> ";
    }

    cout << "\nTotal Distance: "
         << distance[destination] << " km\n";
}

int main() {
    cout << "====================================\n";
    cout << "      DIJKSTRA SHORTEST PATH\n";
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
    int destination = 2;

    dijkstra(start, destination);

    return 0;
}
