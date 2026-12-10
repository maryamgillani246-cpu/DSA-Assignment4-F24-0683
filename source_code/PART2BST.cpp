
#include <iostream>
#include <ctime>
#include <algorithm>
using namespace std;

const int RR = 83;

struct Node {
    int data;
    Node* left;
    Node* right;
};

class BinarySearchTree {
private:
    Node* root;

    Node* insertNode(Node* node, int value) {
        if (node == nullptr) {
            Node* newNode = new Node;
            newNode->data = value;
            newNode->left = nullptr;
            newNode->right = nullptr;
            return newNode;
        }

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);

        return node;
    }

    void inorder(Node* node) {
        if (node == nullptr) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node* node) {
        if (node == nullptr) return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) {
        if (node == nullptr) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    int height(Node* node) {
        if (node == nullptr) return -1;

        return 1 + max(height(node->left),
                       height(node->right));
    }

    Node* findMin(Node* node) {
        while (node != nullptr && node->left != nullptr)
            node = node->left;
        return node;
    }

    Node* findMax(Node* node) {
        while (node != nullptr && node->right != nullptr)
            node = node->right;
        return node;
    }

    Node* deleteNode(Node* node, int value) {
        if (node == nullptr) return nullptr;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data);
        }

        return node;
    }

    bool searchNode(Node* node, int value) {
        if (node == nullptr) return false;
        if (node->data == value) return true;

        if (value < node->data)
            return searchNode(node->left, value);

        return searchNode(node->right, value);
    }

    void displayTree(Node* node, int space) {
        if (node == nullptr) return;

        space += 5;

        displayTree(node->right, space);

        cout << endl;
        for (int i = 5; i < space; i++)
            cout << " ";

        cout << node->data << endl;

        displayTree(node->left, space);
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    void insert(int value) {
        root = insertNode(root, value);
    }

    void displayInorder() {
        inorder(root);
        cout << endl;
    }

    void displayPreorder() {
        preorder(root);
        cout << endl;
    }

    void displayPostorder() {
        postorder(root);
        cout << endl;
    }

    void displayHeight() {
        cout << height(root) << endl;
    }

    void displayMinimum() {
        Node* temp = findMin(root);
        if (temp != nullptr) cout << temp->data << endl;
    }

    void displayMaximum() {
        Node* temp = findMax(root);
        if (temp != nullptr) cout << temp->data << endl;
    }

    void search(int value) {
        if (searchNode(root, value))
            cout << value << " found in BST.\n";
        else
            cout << value << " not found in BST.\n";
    }

    void deleteKey(int value) {
        root = deleteNode(root, value);
        cout << "Node " << value << " deleted successfully.\n";
    }

    void displayStructure() {
        displayTree(root, 0);
    }
};

int main() {
    time_t now = time(0);

    cout << "====================================\n";
    cout << "     DATA STRUCTURES AND ALGORITHMS\n";
    cout << "             ASSIGNMENT 4\n";
    cout << "====================================\n";
    cout << "Name: Maryam Gillani \n";
    cout << "Roll Number: F24-0683\n";
    cout << "Part 2: Binary Search Tree\n";
    cout << "Date and Time: " << ctime(&now);
    cout << "====================================\n";

    int keys[10];

    cout << "\n--- GENERATED BST KEYS ---\n";

    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << "Key " << i + 1 << ": " << keys[i] << endl;
    }

    BinarySearchTree bst;

    cout << "\n--- INSERTING KEYS ---\n";

    for (int i = 0; i < 10; i++) {
        bst.insert(keys[i]);
        cout << keys[i] << " inserted.\n";
    }

    cout << "\n--- ORIGINAL BST STRUCTURE ---\n";
    bst.displayStructure();

    cout << "\n--- INORDER TRAVERSAL ---\n";
    bst.displayInorder();

    cout << "\n--- PREORDER TRAVERSAL ---\n";
    bst.displayPreorder();

    cout << "\n--- POSTORDER TRAVERSAL ---\n";
    bst.displayPostorder();

    cout << "\n--- TREE HEIGHT (EDGES) ---\n";
    bst.displayHeight();

    cout << "\n--- MINIMUM VALUE ---\n";
    bst.displayMinimum();

    cout << "\n--- MAXIMUM VALUE ---\n";
    bst.displayMaximum();

    cout << "\n--- SEARCH KEY_5 ---\n";
    cout << "Key_5 = " << keys[4] << endl;
    bst.search(keys[4]);

    cout << "\n--- DELETE ROOT NODE ---\n";
    cout << "Root = " << keys[0] << endl;
    bst.deleteKey(keys[0]);

    cout << "\n--- UPDATED BST STRUCTURE ---\n";
    bst.displayStructure();

    cout << "\n--- UPDATED INORDER TRAVERSAL ---\n";
    bst.displayInorder();

    cout << "\n====================================\n";
    cout << "         PART 2 COMPLETED\n";
    cout << "====================================\n";

    return 0;
}
