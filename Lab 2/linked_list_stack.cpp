/*
Implementation in linked_list_stack.h
*/

#include "linked_list_stack.h"

#include <iostream>
using namespace std;

int main() {
    // Test normal operations
    LinkedListStack l;
    l.Push(10);
    l.Push(20);
    l.Push(30);

    cout << l.Pop() << endl;
    cout << l.Pop() << endl;
    cout << l.Pop() << endl;

    // Test copy constructor
    l.Push(10);
    l.Push(20);
    l.Push(30);

    LinkedListStack l2(l);

    cout << l2.Pop() << endl;
    cout << l2.Pop() << endl;
    cout << l2.Pop() << endl;

    // Test assignment operator
    l.Push(10);
    l.Push(20);
    l.Push(30);

    LinkedListStack l3;

    l3.Push(1);
    l3.Push(2);

    l3 = l;

    cout << l3.Pop() << endl;
    cout << l3.Pop() << endl;
    cout << l3.Pop() << endl;
}