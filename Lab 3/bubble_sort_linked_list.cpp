#include <iostream>

#include "linked_list.h"
using namespace std;

void BubbleSort(LinkedList& list) {
    Node* head = list.GetHead();
    if (head == NULL) return;
    Node* end = NULL;
    bool swapped = true;
    while (swapped && end != head) {
        swapped = false;
        Node* curr = head;
        while (curr->next_ != end) {
            if (curr->val_ > curr->next_->val_) {
                swap(curr->val_, curr->next_->val_);
                swapped = true;
            }
            curr = curr->next_;
        }
        end = curr;
    }
}

int main() {
    LinkedList list;
    for (int x : {5, 2, 9, 1, 5, 6}) list.PushBack(x);
    BubbleSort(list);
    while (!list.IsEmpty()) cout << list.PopFront() << " ";
    cout << endl;
}
