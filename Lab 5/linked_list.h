#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <string>
using namespace std;

template <typename T>
class Node {
public:
    string key_;
    T val_;
    Node* next_ = NULL;

    Node(string key, T val) : key_(key), val_(val) {}
};

template <typename T>
class LinkedList {
    Node<T>* head_ = NULL;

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

    void PushFront(string key, T val) {
        Node<T>* new_node = new Node<T>(key, val);
        new_node->next_ = head_;
        head_ = new_node;
    }

    bool Delete(string key) {
        Node<T>* parent = nullptr;
        Node<T>* curr = head_;
        while (curr && curr->key_ != key) {
            parent = curr;
            curr = curr->next_;
        }

        // Not found
        if (!curr) return false;

        if (parent)
            parent->next_ = curr->next_;
        else  // we are at head
            head_ = curr->next_;

        delete curr;
        return true;
    }

    Node<T>* GetNode(string key) {
        Node<T>* curr = head_;
        while (curr && curr->key_ != key) {
            curr = curr->next_;
        }
        return curr;
    }

    void CopyFrom(LinkedList& other) {
        if (other.head_ == NULL) return;

        head_ = new Node<T>(other.head_->key_, other.head_->val_);
        Node<T>* curr = head_;
        Node<T>* curr_other = other.head_;

        while (curr_other->next_ != NULL) {
            curr->next_ =
                new Node<T>(curr_other->next_->key_, curr_other->next_->val_);
            curr = curr->next_;
            curr_other = curr_other->next_;
        }
    }

    void Clear() {
        while (head_ != NULL) {
            Node<T>* to_delete = head_;
            head_ = head_->next_;
            delete to_delete;
        }
    }

    bool IsEmpty() { return head_ == NULL; }
};

#endif
