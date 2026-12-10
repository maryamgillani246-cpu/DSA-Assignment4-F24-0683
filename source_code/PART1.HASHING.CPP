
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 14;
const int RR = 83;
const int TOTAL_KEYS = 10;

// Node for Separate Chaining
struct Node {
    string key;
    Node* next;
};

// Hash Table using Separate Chaining
class ChainingHash {
private:
    Node* table[TABLE_SIZE];

public:
    ChainingHash() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

    void insert(string key) {
        int index = hashFunction(key);

        Node* newNode = new Node;
        newNode->key = key;
        newNode->next = nullptr;

        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            Node* temp = table[index];

            while (temp->next != nullptr) {
                temp = temp->next;
            }

            temp->next = newNode;
        }
    }

    bool search(string key) {
        int index = hashFunction(key);
        Node* temp = table[index];

        while (temp != nullptr) {
            if (temp->key == key) {
                return true;
            }

            temp = temp->next;
        }

        return false;
    }

    void deleteKey(string key) {
        int index = hashFunction(key);

        Node* temp = table[index];
        Node* previous = nullptr;

        while (temp != nullptr) {
            if (temp->key == key) {

                if (previous == nullptr) {
                    table[index] = temp->next;
                } else {
                    previous->next = temp->next;
                }

                delete temp;
                cout << key << " deleted successfully.\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << key << " not found.\n";
    }

    void display() {
        cout << "\n--- SEPARATE CHAINING HASH TABLE ---\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";

            Node* temp = table[i];

            if (temp == nullptr) {
                cout << "EMPTY";
            }

            while (temp != nullptr) {
                cout << temp->key;

                if (temp->next != nullptr) {
                    cout << " -> ";
                }

                temp = temp->next;
            }

            cout << endl;
        }
    }

    void displayCollisions() {
        cout << "\n--- CHAINING COLLISIONS ---\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            Node* temp = table[i];

            if (temp != nullptr && temp->next != nullptr) {
                cout << "Index " << i << ": ";

                while (temp != nullptr) {
                    cout << temp->key;

                    if (temp->next != nullptr) {
                        cout << " -> ";
                    }

                    temp = temp->next;
                }

                cout << endl;
            }
        }
    }

    void loadFactor(int count) {
        double factor = (double)count / TABLE_SIZE;

        cout << "Load Factor = " << count << " / "
             << TABLE_SIZE << " = "
             << fixed << setprecision(2) << factor << endl;
    }

    ~ChainingHash() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Node* temp = table[i];

            while (temp != nullptr) {
                Node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
        }
    }
};

// Hash Table using Linear Probing
class LinearProbingHash {
private:
    string table[TABLE_SIZE];
    bool occupied[TABLE_SIZE];
    int collisions;

public:
    LinearProbingHash() {
        collisions = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            occupied[i] = false;
        }
    }

    int hashFunction(string key) {
        int sum = 0;

        for (int i = 0; i < key.length(); i++) {
            sum += (int)key[i];
        }

        return (sum + RR) % TABLE_SIZE;
    }

    void insert(string key) {
        int index = hashFunction(key);
        int originalIndex = index;

        while (occupied[index]) {
            collisions++;
            index = (index + 1) % TABLE_SIZE;
        }

        table[index] = key;
        occupied[index] = true;

        cout << key << " | Hash Index: " << originalIndex
             << " | Final Position: " << index << endl;
    }

    void display() {
        cout << "\n--- LINEAR PROBING HASH TABLE ---\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";

            if (occupied[i]) {
                cout << table[i];
            } else {
                cout << "EMPTY";
            }

            cout << endl;
        }
    }

    void displayCollisions() {
        cout << "\nTotal Linear Probing Collisions: "
             << collisions << endl;
    }
};

// Main Function
int main() {

    time_t now = time(0);

    cout << "============================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                ASSIGNMENT 4\n";
    cout << "============================================\n";
    cout << "Name: Maryam Gillani\n";
    cout << "Roll Number: F24-0683\n";
    cout << "Part 1: Hash Table and Collision Handling\n";
    cout << "Date and Time: " << ctime(&now);
    cout << "============================================\n";

    string places[TOTAL_KEYS] = {
        "Home of Maryam Gillani",
        "Ayub Teaching Hospital",
        "Benazir Bhutto Shaheed Hospital",
        "Ilyasi Mosque",
        "Shimla Hill",
        "Lady Garden",
        "Abbott Museum",
        "COMSATS University Abbottabad",
        "Jalal Baba Auditorium",
        "Sarban Chowk"
    };

    cout << "\nHASH TABLE INFORMATION\n";
    cout << "Roll Number RR: " << RR << endl;
    cout << "Table Size: 11 + (83 mod 5) = "
         << TABLE_SIZE << endl;
    cout << "Hash Function: (ASCII Sum + 83) mod 14\n";

    cout << "\n--- HASH INDEX CALCULATIONS ---\n";

    for (int i = 0; i < TOTAL_KEYS; i++) {
        int sum = 0;

        for (int j = 0; j < places[i].length(); j++) {
            sum += (int)places[i][j];
        }

        int index = (sum + RR) % TABLE_SIZE;

        cout << places[i] << endl;
        cout << "ASCII Sum: " << sum
             << " | Hash Index: " << index << endl;
    }

    // PART A: SEPARATE CHAINING
    cout << "\n============================================\n";
    cout << "       PART A: SEPARATE CHAINING\n";
    cout << "============================================\n";

    ChainingHash chaining;

    for (int i = 0; i < TOTAL_KEYS; i++) {
        chaining.insert(places[i]);
    }

    chaining.display();
    chaining.displayCollisions();

    cout << "\n--- SEARCH EXISTING KEY ---\n";

    string existingKey = "Ilyasi Mosque";

    if (chaining.search(existingKey)) {
        cout << existingKey << " found successfully.\n";
    } else {
        cout << existingKey << " not found.\n";
    }

    cout << "\n--- SEARCH MISSING KEY ---\n";

    string missingKey = "Unknown Place";

    if (chaining.search(missingKey)) {
        cout << missingKey << " found.\n";
    } else {
        cout << missingKey << " not found in the table.\n";
    }

    cout << "\n--- DELETE EXISTING KEY ---\n";

    chaining.deleteKey("Abbott Museum");

    chaining.display();

    cout << "\n--- LOAD FACTOR ---\n";

    chaining.loadFactor(9);

    // PART B: LINEAR PROBING
    cout << "\n============================================\n";
    cout << "       PART B: LINEAR PROBING\n";
    cout << "============================================\n";

    LinearProbingHash linear;

    cout << "\n--- INSERTING ALL 10 KEYS ---\n";

    for (int i = 0; i < TOTAL_KEYS; i++) {
        linear.insert(places[i]);
    }

    linear.display();

    linear.displayCollisions();

    cout << "\n--- METHOD COMPARISON ---\n";

    cout << "Separate chaining stores collided keys in linked lists.\n";
    cout << "Linear probing searches the next available table position.\n";
    cout << "Both methods handle collisions using different techniques.\n";
    cout << "The collision counts help compare their performance.\n";

    cout << "\n============================================\n";
    cout << "          PART 1 COMPLETED\n";
    cout << "============================================\n";

    return 0;
}
