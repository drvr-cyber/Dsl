#include <iostream>

using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    explicit Node(int val) : key(val), left(nullptr), right(nullptr) {}
};

class BST {
private:
    Node* root;

    Node* insertNode(Node* node, int key) {
        if (node == nullptr) {
            return new Node(key);
        }
        if (key < node->key) {
            node->left = insertNode(node->left, key);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key);
        }
        return node;
    }

    bool searchNode(Node* node, int key) const {
        if (node == nullptr) {
            return false;
        }
        if (key == node->key) {
            return true;
        } else if (key < node->key) {
            return searchNode(node->left, key);
        } else {
            return searchNode(node->right, key);
        }
    }

    Node* findMin(Node* node) const {
        while (node && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* deleteNode(Node* node, int key, bool& deleted) {
        if (node == nullptr) {
            return nullptr;
        }

        if (key < node->key) {
            node->left = deleteNode(node->left, key, deleted);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key, deleted);
        } else {
            deleted = true;

            // Case 1 & 2: Zero or one child
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Two children -> replace with inorder successor
            Node* succ = findMin(node->right);
            node->key = succ->key;
            bool dummy = false;
            node->right = deleteNode(node->right, succ->key, dummy);
        }
        return node;
    }

    void inorderDisplay(Node* node) const {
        if (node == nullptr) {
            return;
        }
        inorderDisplay(node->left);
        cout << node->key << " ";
        inorderDisplay(node->right);
    }

    void freeTree(Node* node) {
        if (node == nullptr) {
            return;
        }
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { freeTree(root); }

    void insert(int key) {
        root = insertNode(root, key);
    }

    bool search(int key) const {
        return searchNode(root, key);
    }

    bool remove(int key) {
        bool deleted = false;
        root = deleteNode(root, key, deleted);
        return deleted;
    }

    void displayInorder() const {
        if (root == nullptr) {
            cout << "BST is empty.\n";
            return;
        }
        cout << "Inorder Traversal: ";
        inorderDisplay(root);
        cout << "\n";
    }
};

int main() {
    BST tree;
    int choice, val;

    do {
        cout << "\n1. Insert\n2. Delete\n3. Search\n4. Display (Inorder)\n5. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> val;
                tree.insert(val);
                break;
            case 2:
                cout << "Enter key to delete: ";
                cin >> val;
                if (tree.remove(val))
                    cout << "Deleted " << val << ".\n";
                else
                    cout << "Key " << val << " not found.\n";
                break;
            case 3:
                cout << "Enter key to search: ";
                cin >> val;
                cout << (tree.search(val) ? "Found\n" : "Not Found\n");
                break;
            case 4:
                tree.displayInorder();
                break;
            case 5:
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 5);

    return 0;
}
