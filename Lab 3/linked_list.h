#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdexcept>
using namespace std;

class Node {
public:
    int val_;
    Node* next_ = NULL;

    Node(int val) : val_(val) {}
};

class LinkedList {
    Node* head_ = NULL;
    Node* tail_ = NULL;
    int size_ = 0;

public:
    LinkedList() {};
    ~LinkedList() { Clear(); }

    LinkedList(LinkedList& other) { CopyFrom(other); }

    LinkedList& operator=(LinkedList& other) {
        if (this != &other) {
            Clear();
            CopyFrom(other);
        }
        return *this;
    }

    void Clear() {
        while (head_ != NULL) {
            Node* to_delete = head_;
            head_ = head_->next_;
            delete to_delete;
        }
        tail_ = NULL;
        size_ = 0;
    }

    void PushBack(int val) {
        Node* new_node = new Node(val);
        size_++;
        if (IsEmpty()) {
            head_ = tail_ = new_node;
            return;
        }
        tail_->next_ = new_node;
        tail_ = new_node;
    }

    int PopFront() {
        if (IsEmpty()) throw runtime_error("Can not pop. List is empty.");
        Node* to_delete = head_;
        int to_return = head_->val_;
        head_ = head_->next_;
        if (head_ == NULL) tail_ = NULL;
        delete to_delete;
        size_--;
        return to_return;
    }

    bool IsEmpty() { return head_ == NULL; }

    Node* GetHead() { return head_; }

    int GetSize() { return size_; }

    void CopyFrom(LinkedList& other) {
        if (other.head_ == NULL) return;

        head_ = new Node(other.head_->val_);
        if (other.head_ == other.tail_) tail_ = head_;

        Node* curr = head_;
        Node* curr_other = other.head_;

        while (curr_other->next_ != NULL) {
            curr->next_ = new Node(curr_other->next_->val_);
            curr = curr->next_;
            curr_other = curr_other->next_;
        }
        tail_ = curr;
        size_ = other.size_;
    }
};

#endif
