
#pragma once
#include <cstddef>

template <typename Key, typename Value>
class AVLTree {
private:
    struct Node {
        Key key;
        Value value;
        Node* left;
        Node* right;
        int height;

        Node(const Key& k, const Value& v)
            : key(k), value(v), left(nullptr), right(nullptr), height(1) {
        }
    };

    Node* root;
    std::size_t nodeCount;

    int getHeight(Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        return node->height;
    }

    void updateHeight(Node* node) {
        if (node != nullptr) {
            int leftHeight = getHeight(node->left);
            int rightHeight = getHeight(node->right);

            node->height = 1 + (leftHeight > rightHeight
                ? leftHeight
                : rightHeight);
        }
    }

    int getBalanceFactor(Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        return getHeight(node->left) - getHeight(node->right);
    }

    Node* rotateLeft(Node* node) {
        Node* newRoot = node->right;
        Node* transferredSubtree = newRoot->left;

        newRoot->left = node;
        node->right = transferredSubtree;

        updateHeight(node);
        updateHeight(newRoot);

        return newRoot;
    }

    Node* rotateRight(Node* node) {
        Node* newRoot = node->left;
        Node* transferredSubtree = newRoot->right;

        newRoot->right = node;
        node->left = transferredSubtree;

        updateHeight(node);
        updateHeight(newRoot);

        return newRoot;
    }

    Node* insertRecursive(
        Node* node,
        const Key& key,
        const Value& value,
        bool& inserted
    ) {
        if (node == nullptr) {
            inserted = true;
            return new Node(key, value);
        }

        if (key < node->key) {
            node->left = insertRecursive(
                node->left, key, value, inserted
            );
        }
        else if (node->key < key) {
            node->right = insertRecursive(
                node->right, key, value, inserted
            );
        }
        else {
            inserted = false;
            return node;
        }

        updateHeight(node);

        int balance = getBalanceFactor(node);

        // LL Case
        if (balance > 1 && key < node->left->key) {
            return rotateRight(node);
        }

        // RR Case
        if (balance < -1 && node->right->key < key) {
            return rotateLeft(node);
        }

        // LR Case
        if (balance > 1 && node->left->key < key) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // RL Case
        if (balance < -1 && key < node->right->key) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node* removeRecursive(Node* node, const Key& key, bool& removed) {
        if (node == nullptr) {
            return nullptr;
        }

        if (key < node->key) {
            node->left = removeRecursive(node->left, key, removed);
        }
        else if (node->key < key) {
            node->right = removeRecursive(node->right, key, removed);
        }
        else {
            removed = true;

            // Node has no left child
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            // Node has no right child
            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Node has two children
            Node* temp = findMinNode(node->right);

            node->key = temp->key;
            node->value = temp->value;

            bool dummy = false;
            node->right = removeRecursive(
                node->right, temp->key, dummy
            );
        }

        updateHeight(node);

        int balance = getBalanceFactor(node);

        // LL Case
        if (balance > 1 && getBalanceFactor(node->left) >= 0) {
            return rotateRight(node);
        }

        // LR Case
        if (balance > 1 && getBalanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // RR Case
        if (balance < -1 && getBalanceFactor(node->right) <= 0) {
            return rotateLeft(node);
        }

        // RL Case
        if (balance < -1 && getBalanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node* findMinNode(Node* node) const {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    void destroyTree(Node* node) {
        if (node == nullptr) {
            return;
        }

        destroyTree(node->left);
        destroyTree(node->right);

        delete node;
    }

    void inOrderTraversalRecursive(
        Node* node,
        void (*visit)(const Key&, Value&, void*),
        void* context
    ) {
        if (node == nullptr) {
            return;
        }

        inOrderTraversalRecursive(node->left, visit, context);

        visit(node->key, node->value, context);

        inOrderTraversalRecursive(node->right, visit, context);
    }

public:

    // Constructor: initialize the tree
    AVLTree() : root(nullptr), nodeCount(0) {
    }

    AVLTree(const AVLTree&) = delete;
    AVLTree(AVLTree&&) = delete;

    AVLTree& operator=(const AVLTree&) = delete;
    AVLTree& operator=(AVLTree&&) = delete;

    ~AVLTree() {
        clear();
    }

    bool insert(const Key& key, const Value& value) {
        bool inserted = false;

        root = insertRecursive(root, key, value, inserted);

        if (inserted) {
            nodeCount++;
        }

        return inserted;
    }

    Value* search(const Key& key) {
        Node* current = root;

        while (current != nullptr) {
            if (key < current->key) {
                current = current->left;
            }
            else if (current->key < key) {
                current = current->right;
            }
            else {
                return &(current->value);
            }
        }

        return nullptr;
    }

    bool remove(const Key& key) {
        bool removed = false;

        root = removeRecursive(root, key, removed);

        if (removed) {
            nodeCount--;
        }

        return removed;
    }

    bool contains(const Key& key) const {
        Node* current = root;

        while (current != nullptr) {
            if (key < current->key) {
                current = current->left;
            }
            else if (current->key < key) {
                current = current->right;
            }
            else {
                return true;
            }
        }

        return false;
    }

    int height() const {
        return getHeight(root);
    }

    int size() const {
        return static_cast<int>(nodeCount);
    }

    bool empty() const {
        return root == nullptr;
    }

    void clear() {
        destroyTree(root);

        root = nullptr;
        nodeCount = 0;
    }

    void inOrderTraversal(
        void (*visit)(const Key&, Value&, void*),
        void* context
    ) {
        if (root == nullptr || visit == nullptr) {
            return;
        }

        inOrderTraversalRecursive(root, visit, context);
    }
};
