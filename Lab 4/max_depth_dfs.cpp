#include "bst.h"

int Max(int n1, int n2) {
    if (n1 > n2)
        return n1;
    else
        return n2;
}

// Measures number of nodes, not edges
int MaxDepthDFS(Node* node) {
    if (!node) return 0;
    return 1 + Max(MaxDepthDFS(node->left), MaxDepthDFS(node->right));
}

int main() {
    /*
    Example tree to test function
              8
            /   \
           4     12
          / \
         2   6
        /
       1
      /
     0

    Max depth: 5
    */
    BST b;
    for (int value : {8, 4, 12, 2, 6, 1, 0}) b.Add(value);
    cout << MaxDepthDFS(b.GetRoot()) << endl;
}