/*
Linked List Queue
Implement the same operations using Nodes.

Requirements:
Maintain front and rear pointers.
Enqueue at rear.
Dequeue from front.
Handle the empty Queue.
Handle removing the final node.
Implement clear and destructor.
Define a safe copying policy.
*/

#include <iostream>
using namespace std;

class Node {
public:
    int val_;
    Node* next_ = NULL;

    Node(int val) : val_(val) {}
};

class LinkedListQueue {
    Node* head_ = NULL;
    Node* tail_ = NULL;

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

    void Clear() {
        while (head_ != NULL) {
            Node* to_delete = head_;
            head_ = head_->next_;
            delete to_delete;
        }
        tail_ = NULL;
    }

    void Enqueue(int val) {
        Node* new_node = new Node(val);
        if (IsEmpty()) {
            head_ = tail_ = new_node;
            return;
        }
        tail_->next_ = new_node;
        tail_ = new_node;
    }

    int Dequeue() {
        if (IsEmpty()) throw runtime_error("Can not dequeue. Queue is empty.");
        Node* to_delete = head_;
        int to_return = head_->val_;
        head_ = head_->next_;
        if (head_ == NULL) tail_ = NULL;
        delete to_delete;
        return to_return;
    }

    bool IsEmpty() { return head_ == NULL; }

    void CopyFrom(LinkedListQueue& other) {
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
    }
};

int main() {
    LinkedListQueue q;
    cout << "Empty at start: " << q.IsEmpty() << endl;  // expect 1

    q.Enqueue(1);
    q.Enqueue(2);
    q.Enqueue(3);

    LinkedListQueue copy(q);    // copy constructor
    LinkedListQueue assigned;
    assigned = q;               // copy assignment

    cout << "Dequeue q: ";
    while (!q.IsEmpty()) cout << q.Dequeue() << " ";  // expect 1 2 3
    cout << endl;

    q.Enqueue(10);              // reuse after removing the final node
    cout << "After reuse: " << q.Dequeue() << endl;   // expect 10

    copy.Enqueue(4);            // copy must have a valid tail
    cout << "Dequeue copy: ";
    while (!copy.IsEmpty()) cout << copy.Dequeue() << " ";  // expect 1 2 3 4
    cout << endl;

    cout << "Dequeue assigned: ";
    while (!assigned.IsEmpty()) cout << assigned.Dequeue() << " ";  // expect 1 2 3
    cout << endl;

    try {
        q.Dequeue();            // empty queue
    } catch (const runtime_error& e) {
        cout << "Caught: " << e.what() << endl;
    }
}