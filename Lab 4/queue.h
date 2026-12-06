#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

template <typename T>
class ListNode {
public:
    T val_;
    ListNode* next_ = NULL;

    ListNode(const T& val) : val_(val) {}
};

template <typename T>
class LinkedListQueue {
    ListNode<T>* head_ = NULL;
    ListNode<T>* tail_ = NULL;
    int size_ = 0;

public:
    LinkedListQueue() {};
    ~LinkedListQueue() { Clear(); }

    LinkedListQueue(LinkedListQueue& other) { CopyFrom(other); }

    LinkedListQueue& operator=(LinkedListQueue& other) {
        if (this != &other) {
            Clear();
            CopyFrom(other);
        }
        return *this;
    }

    int GetSize() { return size_; }

    void Clear() {
        while (head_ != NULL) {
            ListNode<T>* to_delete = head_;
            head_ = head_->next_;
            delete to_delete;
        }
        tail_ = NULL;
        size_ = 0;
    }

    void Enqueue(const T& val) {
        ListNode<T>* new_ListNode = new ListNode<T>(val);
        size_++;
        if (IsEmpty()) {
            head_ = tail_ = new_ListNode;
            return;
        }
        tail_->next_ = new_ListNode;
        tail_ = new_ListNode;
    }

    T Dequeue() {
        if (IsEmpty()) throw runtime_error("Can not dequeue. Queue is empty.");
        ListNode<T>* to_delete = head_;
        T to_return = head_->val_;
        head_ = head_->next_;
        if (head_ == NULL) tail_ = NULL;
        delete to_delete;
        size_--;
        return to_return;
    }

    bool IsEmpty() { return head_ == NULL; }

    void CopyFrom(LinkedListQueue& other) {
        if (other.head_ == NULL) return;

        size_ = other.size_;
        head_ = new ListNode<T>(other.head_->val_);
        if (other.head_ == other.tail_) tail_ = head_;

        ListNode<T>* curr = head_;
        ListNode<T>* curr_other = other.head_;

        while (curr_other->next_ != NULL) {
            curr->next_ = new ListNode<T>(curr_other->next_->val_);
            curr = curr->next_;
            curr_other = curr_other->next_;
        }
        tail_ = curr;
    }
};

#endif