/*
Implement the same operations using Nodes.

Requirements:

Push at head.
Pop from head.
Implement destructor.
Implement clear.
Prevent unsafe shallow copying.
*/

#ifndef LINKED_LIST_STACK_H
#define LINKED_LIST_STACK_H

#include <stdexcept>
using namespace std;

class Node {
public:
    int val_;
    Node* next_ = NULL;

    Node(int val) : val_(val) {}
};

class LinkedListStack {
    Node* head_ = NULL;

public:
    LinkedListStack() {};
    ~LinkedListStack() { Clear(); }

    LinkedListStack(LinkedListStack& other) { CopyFrom(other); }

    LinkedListStack& operator=(LinkedListStack& other) {
        if (this != &other) {
            Clear();
            CopyFrom(other);
        }
        return *this;
    }

    void Push(int val) {
        Node* new_node = new Node(val);
        new_node->next_ = head_;
        head_ = new_node;
    }

    int Pop() {
        if (head_ == NULL) throw logic_error("Can not pop. Stack is empty.");
        Node* to_delete = head_;
        int to_return = head_->val_;

        head_ = head_->next_;
        delete to_delete;
        return to_return;
    }

    void CopyFrom(LinkedListStack& other) {
        if (other.head_ == NULL) return;

        head_ = new Node(other.head_->val_);
        Node* curr = head_;
        Node* curr_other = other.head_;

        while (curr_other->next_ != NULL) {
            curr->next_ = new Node(curr_other->next_->val_);
            curr = curr->next_;
            curr_other = curr_other->next_;
        }
    }

    void Clear() {
        while (head_ != NULL) {
            Node* to_delete = head_;
            head_ = head_->next_;
            delete to_delete;
        }
    }

    bool IsEmpty() { return head_ == NULL; }
};

#endif
