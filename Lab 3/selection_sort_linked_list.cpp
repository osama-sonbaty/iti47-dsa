#include <iostream>

#include "linked_list.h"
using namespace std;

void SelectionSort(LinkedList& list) {
    for (Node* i = list.GetHead(); i != NULL; i = i->next_) {
        Node* min_node = i;
        for (Node* j = i->next_; j != NULL; j = j->next_) {
            if (j->val_ < min_node->val_) min_node = j;
        }
        if (min_node != i) swap(i->val_, min_node->val_);
    }
}

int main() {
    LinkedList list;
    for (int x : {5, 2, 9, 1, 5, 6}) list.PushBack(x);
    SelectionSort(list);
    while (!list.IsEmpty()) cout << list.PopFront() << " ";
    cout << endl;
}
