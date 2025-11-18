#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

//       AVL NODE
struct Node {
    string key;
    Node* left;
    Node* right;
    int height;

    Node(const string& k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

//       AVL HELPERS
int height(Node* n) {
    return (n == nullptr) ? 0 : n->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int getBalance(Node* n) {
    return (n == nullptr) ? 0 : height(n->left) - height(n->right);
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

//       AVL INSERTION
Node* insert(Node* node, const string& key) {
    if (node == nullptr)
        return new Node(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node; // duplicate, do nothing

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

//     PREFIX SEARCH
void prefixSearch(Node* root, const string& prefix, vector<string>& results) {
    if (!root) return;

    if (root->key.compare(0, prefix.size(), prefix) == 0)
        results.push_back(root->key);

    if (root->key >= prefix)
        prefixSearch(root->left, prefix, results);

    if (root->key <= prefix + char(127))
        prefixSearch(root->right, prefix, results);
}

//      LOAD DICTIONARY
Node* loadDictionary(const string& filename) {
    ifstream file(filename);
    string word;
    Node* root = nullptr;

    while (file >> word) {
        root = insert(root, word);
    }

    return root;
}

int main() {
    Node* root = loadDictionary("dictionary.txt");

    cout << "Autocomplete system ready. Type a word prefix (or 'exit' to quit):\n";
    string input;

    while (true) {
        cout << "\n> ";
        getline(cin, input);
        if (input == "exit") break;

        vector<string> suggestions;
        prefixSearch(root, input, suggestions);

        if (suggestions.empty()) {
            cout << "No matches found.";
        } else {
            cout << "Suggestions:\n";
            for (const string& word : suggestions)
                cout << word << "\n";
        }
    }

    return 0;
}