
#include <iostream>
#include <string>
using namespace std;

// Stores transaction information
struct Transaction {
    int id;
    double amount;
    string riskLevel;

    Transaction(int id, double amount, string riskLevel) {
        this->id = id;
        this->amount = amount;
        this->riskLevel = riskLevel;
    }
};

// Represents one BST node
struct Node {
    Transaction data;
    Node* left;
    Node* right;

    Node(Transaction transaction) : data(transaction) {
        left = nullptr;
        right = nullptr;
    }
};

class TransactionBST {
private:
    Node* root;

    // Insert a transaction
    Node* insert(Node* current, Transaction transaction) {
        if (current == nullptr) {
            return new Node(transaction);
        }

        if (transaction.id < current->data.id) {
            current->left = insert(current->left, transaction);
        }
        else if (transaction.id > current->data.id) {
            current->right = insert(current->right, transaction);
        }
        else {
            cout << "Duplicate Transaction ID ignored: "
                 << transaction.id << endl;
        }

        return current;
    }

    // Search for a transaction
    Node* search(Node* current, int id) {
        if (current == nullptr || current->data.id == id) {
            return current;
        }

        if (id < current->data.id) {
            return search(current->left, id);
        }

        return search(current->right, id);
    }

    // Find the smallest node in a subtree
    Node* findMin(Node* current) {
        while (current != nullptr && current->left != nullptr) {
            current = current->left;
        }

        return current;
    }

    // Delete a transaction
    Node* remove(Node* current, int id) {
        if (current == nullptr) {
            return nullptr;
        }

        if (id < current->data.id) {
            current->left = remove(current->left, id);
        }
        else if (id > current->data.id) {
            current->right = remove(current->right, id);
        }
        else {
            // Case 1: No child (leaf node)
            if (current->left == nullptr &&
                current->right == nullptr) {
                delete current;
                return nullptr;
            }

            // Case 2: Only right child
            if (current->left == nullptr) {
                Node* temp = current->right;
                delete current;
                return temp;
            }

            // Case 2: Only left child
            if (current->right == nullptr) {
                Node* temp = current->left;
                delete current;
                return temp;
            }

            // Case 3: Two children
            Node* successor = findMin(current->right);

            current->data = successor->data;

            current->right = remove(
                current->right,
                successor->data.id
            );
        }

        return current;
    }

    // Pre-Order: Root, Left, Right
    void preOrder(Node* current) {
        if (current == nullptr) return;

        cout << current->data.id << " ";
        preOrder(current->left);
        preOrder(current->right);
    }

    // In-Order: Left, Root, Right
    void inOrder(Node* current) {
        if (current == nullptr) return;

        inOrder(current->left);
        cout << current->data.id << " ";
        inOrder(current->right);
    }

    // Post-Order: Left, Right, Root
    void postOrder(Node* current) {
        if (current == nullptr) return;

        postOrder(current->left);
        postOrder(current->right);
        cout << current->data.id << " ";
    }

    // Release allocated memory
    void clear(Node* current) {
        if (current == nullptr) return;

        clear(current->left);
        clear(current->right);
        delete current;
    }

public:
    TransactionBST() {
        root = nullptr;
    }

    ~TransactionBST() {
        clear(root);
    }

    void insert(Transaction transaction) {
        root = insert(root, transaction);
    }

    void search(int id) {
        Node* result = search(root, id);

        if (result != nullptr) {
            cout << "Transaction found!" << endl;
            cout << "ID: " << result->data.id << endl;
            cout << "Amount: " << result->data.amount << endl;
            cout << "Risk: " << result->data.riskLevel << endl;
        }
        else {
            cout << "Transaction not found!" << endl;
        }
    }

    void remove(int id) {
        root = remove(root, id);
    }

    void displayTraversals() {
        cout << "\nPre-Order: ";
        preOrder(root);

        cout << "\nIn-Order: ";
        inOrder(root);

        cout << "\nPost-Order: ";
        postOrder(root);

        cout << endl;
    }
};

// Main function
int main() {
    TransactionBST bst;

    // Insert transactions
    bst.insert(Transaction(50, 10000, "Critical"));
    bst.insert(Transaction(30, 5000, "Warning"));
    bst.insert(Transaction(70, 15000, "Critical"));
    bst.insert(Transaction(20, 2000, "Informational"));
    bst.insert(Transaction(40, 8000, "Warning"));
    bst.insert(Transaction(60, 12000, "Critical"));
    bst.insert(Transaction(80, 3000, "Informational"));

    cout << "Initial BST:";
    bst.displayTraversals();

    // Search transaction
    cout << "\nSearching for Transaction ID 40:\n";
    bst.search(40);

    // Delete a leaf node
    cout << "\nDeleting leaf node 20:";
    bst.remove(20);
    bst.displayTraversals();

    // Delete a node with one child
    cout << "\nDeleting node 30 (one child):";
    bst.remove(30);
    bst.displayTraversals();

    // Delete a node with two children
    cout << "\nDeleting node 50 (two children):";
    bst.remove(50);
    bst.displayTraversals();

    return 0;
}
