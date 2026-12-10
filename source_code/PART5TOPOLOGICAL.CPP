
#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;

string courses[MAX] = {
    "Programming",
    "Data Structures",
    "Database",
    "Operating Systems",
    "Algorithms",
    "Artificial Intelligence"
};

int graph[MAX][MAX] = {0};
int indegree[MAX] = {0};

class ArrayQueue {
private:
    int items[MAX];
    int front, rear;

public:
    ArrayQueue() {
        front = 0;
        rear = -1;
    }

    bool isEmpty() {
        return front > rear;
    }

    void enqueue(int value) {
        if (rear < MAX - 1) {
            items[++rear] = value;
        }
    }

    int dequeue() {
        if (isEmpty()) {
            return -1;
        }
        return items[front++];
    }
};

void addDependency(int from, int to) {
    if (graph[from][to] == 0) {
        graph[from][to] = 1;
        indegree[to]++;
    }
}

void displayGraph() {
    cout << "\nCourse Dependencies:\n";

    for (int i = 0; i < 6; i++) {
        cout << courses[i] << " -> ";

        for (int j = 0; j < 6; j++) {
            if (graph[i][j] == 1) {
                cout << courses[j] << ", ";
            }
        }

        cout << endl;
    }
}

void topologicalSort() {
    int tempIndegree[MAX];

    for (int i = 0; i < 6; i++) {
        tempIndegree[i] = indegree[i];
    }

    ArrayQueue q;

    for (int i = 0; i < 6; i++) {
        if (tempIndegree[i] == 0) {
            q.enqueue(i);
        }
    }

    int count = 0;

    cout << "\nTopological Order:\n";

    while (!q.isEmpty()) {
        int current = q.dequeue();

        cout << courses[current] << endl;
        count++;

        for (int j = 0; j < 6; j++) {
            if (graph[current][j] == 1) {
                tempIndegree[j]--;

                if (tempIndegree[j] == 0) {
                    q.enqueue(j);
                }
            }
        }
    }

    if (count != 6) {
        cout << "\nCycle detected! Topological sorting is not possible.\n";
    } else {
        cout << "\nNo cycle detected. Topological sorting completed.\n";
    }
}

int main() {
    cout << "====================================\n";
    cout << "       DSA ASSIGNMENT 4 - PART 5\n";
    cout << "       Topological Sorting\n";
    cout << "       Name: Maryam Gillani\n";
    cout << "       Roll No: F24-0683\n";
    cout << "====================================\n";

    addDependency(0, 1);
    addDependency(0, 2);
    addDependency(1, 3);
    addDependency(1, 4);
    addDependency(2, 4);
    addDependency(3, 5);
    addDependency(4, 5);

    displayGraph();
    topologicalSort();

    return 0;
}
