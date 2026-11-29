/*
Circular Queue
Implement:

void enqueue(int value);
void dequeue();
int front();
int back();
bool empty();
bool full();
int size();
Requirements:
Use a fixed array.
Start with capacity 5.
Use modulo for wrap-around.
Track the number of elements.
Avoid shifting elements.
*/

#include <iostream>
using namespace std;

class CircularQueue {
    int* q_;
    int head_ = -1;
    int tail_ = -1;
    int size_;

public:
    CircularQueue(int size = 5) : size_(size), q_(new int[size]) {}
    ~CircularQueue() { delete[] q_; }

    bool IsEmpty() { return head_ == -1; }
    bool IsFull() { return (tail_ + 1) % size_ == head_; }

    void Enqueue(int val) {
        if (IsFull()) throw runtime_error("Queue is full.");

        if (IsEmpty()) {
            head_ = tail_ = 0;
        } else {
            tail_ = (tail_ + 1) % size_;
        }
        q_[tail_] = val;
    }

    int Dequeue() {
        if (IsEmpty()) throw runtime_error("Queue is empty.");
        int val = q_[head_];

        if (head_ == tail_) {
            head_ = tail_ = -1;
        } else {
            head_ = (head_ + 1) % size_;
        }
        return val;
    }

    int Front() {
        if (IsEmpty()) throw runtime_error("Queue is empty.");
        return q_[head_];
    }

    int Back() {
        if (IsEmpty()) throw runtime_error("Queue is empty.");
        return q_[tail_];
    }

    int GetCount() {
        if (IsEmpty()) return 0;
        return (tail_ - head_ + size_) % size_ + 1;
    }
};

int main() {
    CircularQueue q;
    cout << "Empty at start: " << q.IsEmpty() << endl;  // expect 1

    for (int i = 1; i <= 5; i++) q.Enqueue(i);
    cout << "Full after 5: " << q.IsFull() << endl;  // expect 1
    cout << "Count: " << q.GetCount() << endl;       // expect 5
    cout << "Front/Back: " << q.Front() << " " << q.Back()
         << endl;  // expect 1 5

    try {
        q.Enqueue(6);  // full queue
    } catch (const runtime_error& e) {
        cout << "Caught: " << e.what() << endl;
    }

    cout << "Dequeue 2: " << q.Dequeue() << " " << q.Dequeue()
         << endl;  // expect 1 2
    q.Enqueue(6);  // wrap-around
    q.Enqueue(7);
    cout << "Front/Back after wrap: " << q.Front() << " " << q.Back()
         << endl;                               // expect 3 7
    cout << "Count: " << q.GetCount() << endl;  // expect 5

    cout << "Dequeue all: ";
    while (!q.IsEmpty()) cout << q.Dequeue() << " ";  // expect 3 4 5 6 7
    cout << endl;

    q.Enqueue(10);  // reuse after emptying
    cout << "After reuse: " << q.Front() << " count " << q.GetCount()
         << endl;  // expect 10 count 1
    q.Dequeue();

    try {
        q.Dequeue();  // empty queue
    } catch (const runtime_error& e) {
        cout << "Caught: " << e.what() << endl;
    }
}
