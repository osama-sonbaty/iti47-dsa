#include <iostream>

#include "linked_list.h"
using namespace std;

Node* BinarySearch(LinkedList& list, int target) {
    Node* start = list.GetHead();
    int left = 0;
    int right = list.GetSize() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        Node* mid_node = start;
        for (int i = left; i < mid; i++) mid_node = mid_node->next_;

        if (mid_node->val_ == target) return mid_node;
        if (mid_node->val_ < target) {
            start = mid_node->next_;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return NULL;
}

int main() {
    LinkedList list;
    Node* res;
    for (int x : {1, 3, 5, 7, 9, 11}) list.PushBack(x);
    res = BinarySearch(list, 7);
    res ? cout << "Found" << endl : cout << "Not Found";
    res = BinarySearch(list, 4);
    res ? cout << "Found" << endl : cout << "Not Found";
}
