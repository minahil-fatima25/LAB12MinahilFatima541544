#include <iostream>
using namespace std;

struct Node {
    int key;
    int count;       // Number of times this value appears
    int height;
    Node* left;
    Node* right;
};

int height(Node* node) {
    return node == NULL ? 0 : node->height;
}

int maxValue(int a, int b) {
    return a > b ? a : b;
}

void updateHeight(Node* node) {
    node->height = 1 + maxValue(height(node->left), height(node->right));
}

int balanceFactor(Node* node) {
    return node == NULL ? 0 : height(node->left) - height(node->right);
}

Node* rotateRight(Node* root) {
    Node* newRoot = root->left;
    Node* movedSubtree = newRoot->right;

    newRoot->right = root;
    root->left = movedSubtree;

    updateHeight(root);
    updateHeight(newRoot);
    return newRoot;
}

Node* rotateLeft(Node* root) {
    Node* newRoot = root->right;
    Node* movedSubtree = newRoot->left;

    newRoot->left = root;
    root->right = movedSubtree;

    updateHeight(root);
    updateHeight(newRoot);
    return newRoot;
}

// Check balance and rotate automatically when needed.
Node* rebalance(Node* root) {
    if (root == NULL)
        return root;

    updateHeight(root);
    int balance = balanceFactor(root);

    if (balance > 1) {
        if (balanceFactor(root->left) < 0)
            root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (balance < -1) {
        if (balanceFactor(root->right) > 0)
            root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

Node* createNode(int value) {
    Node* node = new Node;
    node->key = value;
    node->count = 1;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node* insertValue(Node* root, int value) {
    if (root == NULL)
        return createNode(value);

    if (value < root->key)
        root->left = insertValue(root->left, value);
    else if (value > root->key)
        root->right = insertValue(root->right, value);
    else
        root->count++;

    return rebalance(root);
}

Node* findValue(Node* root, int value) {
    if (root == NULL || root->key == value)
        return root;

    if (value < root->key)
        return findValue(root->left, value);

    return findValue(root->right, value);
}

Node* minimumNode(Node* root) {
    while (root != NULL && root->left != NULL)
        root = root->left;
    return root;
}

Node* maximumNode(Node* root) {
    while (root != NULL && root->right != NULL)
        root = root->right;
    return root;
}

// Removes a whole node; used when replacing a deleted node with its successor.
Node* removeWholeNode(Node* root, int value) {
    if (root == NULL)
        return NULL;

    if (value < root->key) {
        root->left = removeWholeNode(root->left, value);
    } else if (value > root->key) {
        root->right = removeWholeNode(root->right, value);
    } else {
        if (root->left == NULL) {
            Node* replacement = root->right;
            delete root;
            return replacement;
        }

        if (root->right == NULL) {
            Node* replacement = root->left;
            delete root;
            return replacement;
        }

        Node* successor = minimumNode(root->right);
        root->key = successor->key;
        root->count = successor->count;
        root->right = removeWholeNode(root->right, successor->key);
    }

    return rebalance(root);
}

Node* deleteValue(Node* root, int value) {
    if (root == NULL)
        return NULL;

    if (value < root->key) {
        root->left = deleteValue(root->left, value);
    } else if (value > root->key) {
        root->right = deleteValue(root->right, value);
    } else {
        // Remove one copy if the value occurs more than once.
        if (root->count > 1) {
            root->count--;
            return rebalance(root);
        }

        if (root->left == NULL) {
            Node* replacement = root->right;
            delete root;
            return replacement;
        }

        if (root->right == NULL) {
            Node* replacement = root->left;
            delete root;
            return replacement;
        }

        Node* successor = minimumNode(root->right);
        root->key = successor->key;
        root->count = successor->count;
        root->right = removeWholeNode(root->right, successor->key);
    }

    return rebalance(root);
}

// Print the tree sideways, with the right branch above the node.
void printTree(Node* root, int depth = 0) {
    if (root == NULL)
        return;

    printTree(root->right, depth + 1);

    for (int i = 0; i < depth; i++)
        cout << "    ";

    cout << root->key << " (" << root->count << ")" << endl;
    printTree(root->left, depth + 1);
}

void printTopK(Node* root, int mode, int& remaining,
               long long& sum, bool& first) {
    if (root == NULL || remaining == 0)
        return;

    // Minimum uses ascending order; maximum and sum use descending order.
    if (mode == 2) {
        printTopK(root->left, mode, remaining, sum, first);
    } else {
        printTopK(root->right, mode, remaining, sum, first);
    }

    for (int i = 0; i < root->count && remaining > 0; i++) {
        if (!first)
            cout << ", ";

        cout << root->key;
        first = false;
        sum += root->key;
        remaining--;
    }

    if (mode == 2) {
        printTopK(root->right, mode, remaining, sum, first);
    } else {
        printTopK(root->left, mode, remaining, sum, first);
    }
}

int countValues(Node* root) {
    if (root == NULL)
        return 0;

    return root->count + countValues(root->left) + countValues(root->right);
}

void deleteTree(Node* root) {
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Node* root = NULL;
    int numberOfValues;

    cout << "How many values do you want to insert? ";
    cin >> numberOfValues;

    for (int i = 0; i < numberOfValues; i++) {
        int value;
        cout << "Enter value " << i + 1 << ": ";
        cin >> value;

        root = insertValue(root, value);
        cout << "Tree after insertion and automatic balancing:\n";
        printTree(root);
    }

    int choice;

    do {
        cout << "\n--- AVL Tree Menu ---\n";
        cout << "1. Insert a value\n";
        cout << "2. Update one value\n";
        cout << "3. Query top k values\n";
        cout << "4. Delete top k values\n";
        cout << "5. Print tree\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int value;
            cout << "Enter value: ";
            cin >> value;

            root = insertValue(root, value);
            cout << "Tree after insertion:\n";
            printTree(root);
        } else if (choice == 2) {
            int oldValue, newValue;
            cout << "Enter value to update and its new value: ";
            cin >> oldValue >> newValue;

            if (findValue(root, oldValue) == NULL) {
                cout << "That value is not in the tree.\n";
            } else {
                root = deleteValue(root, oldValue);
                root = insertValue(root, newValue);
                cout << "Tree after update and automatic balancing:\n";
                printTree(root);
            }
        } else if (choice == 3 || choice == 4) {
            if (root == NULL) {
                cout << "The tree is empty.\n";
                continue;
            }

            int mode, k;
            cout << "Choose criterion: 1 Maximum, 2 Minimum, 3 Maximum sum: ";
            cin >> mode;
            cout << "Enter k: ";
            cin >> k;

            int available = countValues(root);
            if (k > available)
                k = available;

            if (k <= 0) {
                cout << "k must be greater than zero.\n";
                continue;
            }

            if (choice == 3) {
                int remaining = k;
                long long sum = 0;
                bool first = true;

                cout << "Selected values: ";
                printTopK(root, mode, remaining, sum, first);
                cout << endl;

                if (mode == 3)
                    cout << "Sum of the " << k << " largest values: " << sum << endl;
            } else {
                for (int i = 0; i < k && root != NULL; i++) {
                    Node* target = (mode == 2) ? minimumNode(root) : maximumNode(root);
                    int value = target->key;

                    cout << "Deleting " << value << "...\n";
                    root = deleteValue(root, value);

                    cout << "Tree after deletion and automatic balancing:\n";
                    printTree(root);
                }
            }
        } else if (choice == 5) {
            printTree(root);
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    deleteTree(root);
    return 0;
}