/*
Compute Factorial Using an Explicit Stack (No Recursion)
Given a non-negative integer n, write a program to compute its factorial (n!)
using an explicit stack data structure (without using recursion).
*/

#include <iostream>

#include "linked_list_stack.h"
using namespace std;

int Factorial(int n) {
    if (n == 0 || n == 1) {
        return 1;
    }

    LinkedListStack stack;

    for (int i = n; i > 0; i--) {
        stack.Push(i);
    }

    int val1;
    int val2;
    while (true) {
        val1 = stack.Pop();
        // Check if we reached the end and only 1 value is left, return it
        if (stack.IsEmpty()) return val1;

        val2 = stack.Pop();
        stack.Push(val1 * val2);
    }
}

int main() {
    cout << Factorial(5) << endl;
    cout << Factorial(4) << endl;
    cout << Factorial(3) << endl;
    cout << Factorial(2) << endl;
    cout << Factorial(1) << endl;
    cout << Factorial(0) << endl;
}