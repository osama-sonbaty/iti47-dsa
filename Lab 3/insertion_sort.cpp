#include <iostream>
using namespace std;

/*
- The idea of insertion sort is, we have a left sorted side, and right unsorted
side
- we pick elements from the right (unsorted) side one by one, and insert them
into their correct position on the left (sorted) side.
- at the start, everything is on the right side
- if we pick the first element, its already considered sorted since there is
nothing on the left side
- so we start with the second element. Now the left side has the first element,
the second element is the "key", and the right side is unsorted
- We want to insert the key in the right place, so we compare it with each
element on the left side
- if the key is smaller, we shift the element right
- until we find the key is larger (or equal) or we are at the start of the
array, we insert it to the right of the current element (empty spot since the
larger elements were shifted right)
*/

void InsertionSort(int* arr, int size) {
    if (size < 2) return;

    // we start with 1 because 0th element is already considered sorted
    // there is nothing to its left to compare it to
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        // we want to compare the key to all the elements on the right side
        // we also want to loop right to left, otherwise, we
        // would override the sorted data while shifting the elements right
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];  // shift right
            j--;
        }
        arr[j + 1] = key;  // since j was decremented below the empty spot
    }
}

int main() {
    int arr[] = {3, 1, 4, 5, 6, 0, 2};
    int size = 7;

    cout << "Unsorted: ";
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
    cout << "\nSorted:   ";
    InsertionSort(arr, size);
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
}
