#include <iostream>
#include <queue>
#include <stack>
#include <vector>
using namespace std;

/* =========================
   GOODS ADT
========================= */

class Goods {
private:
    string name;
    string type;
    double weight;

public:
    Goods(string n, string t, double w) {
        name = n;
        type = t;
        weight = w;
    }

    void updateWeight(double w) {
        weight = w;
    }

    void display() {
        cout << "Name: " << name
            << " | Type: " << type
            << " | Weight: " << weight << endl;
    }

    double getWeight() {
        return weight;
    }
};

/* =========================
   BUBBLE SORT
========================= */

void bubbleSort(vector<int>& arr) {

    int n = arr.size();

    for (int i = 0;i < n - 1;i++) {
        for (int j = 0;j < n - i - 1;j++) {

            if (arr[j] < arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }

        }
    }
}

void printWeights(vector<int> arr) {

    for (int w : arr)
        cout << w << " ";

    cout << endl;
}

/* =========================
   AVL TREE
========================= */

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;
};

int height(Node* n) {

    if (n == NULL)
        return 0;

    return n->height;
}

Node* newNode(int key) {

    Node* node = new Node();
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;

    return node;
}

int getBalance(Node* n) {

    if (n == NULL)
        return 0;

    return height(n->left) - height(n->right);
}

Node* rightRotate(Node* y) {

    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {

    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

Node* insert(Node* node, int key) {

    if (node == NULL)
        return newNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);

    else if (key > node->key)
        node->right = insert(node->right, key);

    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void preorder(Node* root) {

    if (root != NULL) {

        cout << root->key << " ";
        preorder(root->left);
        preorder(root->right);

    }
}

/* =========================
   MAIN PROGRAM
========================= */

int main() {

    cout << "===== SWIFT LOAD LOGISTICS SYSTEM =====\n";

    /* GOODS ADT */

    cout << "\n--- GOODS DATA ---\n";

    Goods g1("Laptop", "Electronics", 2.5);
    Goods g2("Shoes", "Fashion", 1.2);
    Goods g3("Phone", "Electronics", 0.5);

    g1.display();
    g2.display();
    g3.display();


    /* QUEUE (FIFO) */

    cout << "\n--- TRUCK LOADING QUEUE (FIFO) ---\n";

    queue<string> trucks;

    trucks.push("Truck A");
    trucks.push("Truck B");
    trucks.push("Truck C");

    while (!trucks.empty()) {

        cout << "Loading: " << trucks.front() << endl;
        trucks.pop();

    }


    /* STACK (LIFO) */

    cout << "\n--- STACK OPERATIONS (FUNCTION MEMORY) ---\n";

    stack<string> operations;

    operations.push("Load Cargo");
    operations.push("Check Weight");
    operations.push("Dispatch Truck");

    cout << "Current Operation: " << operations.top() << endl;


    /* SORTING */

    cout << "\n--- SORTING CARGO WEIGHTS ---\n";

    vector<int> weights = { 45,12,78,34,56,23,67,89,11,90,44,29 };

    bubbleSort(weights);

    printWeights(weights);


    /* AVL TREE */

    cout << "\n--- AVL TREE INVENTORY ---\n";

    Node* root = NULL;

    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 10);
    root = insert(root, 25);
    root = insert(root, 50);

    cout << "Preorder traversal:\n";
    preorder(root);

    cout << endl;

    return 0;
}