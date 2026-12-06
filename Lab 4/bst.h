#ifndef BST_H
#define BST_H

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left = nullptr;
    Node* right = nullptr;

    Node(int data) : data(data) {}
};

class BST {
    Node* root = nullptr;

public:
    BST() {}
    ~BST() { Destroy(root); }

    Node* GetRoot() { return root; }

    void Add(int data) {
        if (!root) {
            root = new Node(data);
            return;
        }

        Node* curr = root;
        Node* parent = nullptr;
        while (curr) {
            parent = curr;
            if (data > curr->data)
                curr = curr->right;
            else if (data < curr->data)
                curr = curr->left;
            else
                return;  // duplicate value so don't add the new number
        }

        if (data > parent->data)
            parent->right = new Node(data);
        else
            parent->left = new Node(data);
    }

    Node* FindNode(int data) {
        Node* curr = root;
        while (curr) {
            if (data == curr->data)
                return curr;
            else if (data > curr->data)
                curr = curr->right;
            else
                curr = curr->left;
        }
        return curr;
    }

    // This is what the user calls. Internally it calls another version of
    // Delete defined in the private section
    void Delete(int data) {
        if (!root) return;
        Node* parent = nullptr;
        Node* curr = root;

        while (curr && data != curr->data) {
            parent = curr;
            data > curr->data ? curr = curr->right : curr = curr->left;
        }

        // call the private version of delete
        if (curr) Delete(curr, parent);
    }

    void Print() {
        PrintInOrder(root);
        cout << endl;
    }

private:
    static void Destroy(Node* node) {
        if (!node) return;
        Destroy(node->left);
        Destroy(node->right);
        delete node;
    }

    void Delete(Node* node, Node* parent) {
        if (!node) return;
        // If we only have a right node, or we have no left or right
        if (!node->left) {
            // no parent means we are at root
            if (!parent)
                root = node->right;
            else if (node == parent->left)
                parent->left = node->right;
            else
                parent->right = node->right;
            delete node;

        } else if (!node->right) {  // if we only have a left child
            if (!parent)
                root = node->left;
            else if (node == parent->left)
                parent->left = node->left;
            else
                parent->right = node->left;
            delete node;
        } else {  // if we have 2 children, swap value with min of right subtree
            Node* min = node->right;  // right subtree
            Node* min_parent = node;
            while (min->left) {  // keep going left until there is nothing
                min_parent = min;
                min = min->left;
            }
            node->data = min->data;  // assign the min value to the current node
            this->Delete(min, min_parent);  // Delete the minimum
        }
        return;
    }

    void PrintInOrder(Node* node) {
        if (!node) {
            return;
        }
        PrintInOrder(node->left);
        cout << node->data << "  ";
        PrintInOrder(node->right);
    }
};

#endif
