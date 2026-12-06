#include "bst.h"
#include "queue.h"

int MaxDepthBFS(Node* root) {
    if (!root) return 0;

    // Use Linked List queue implem. from lab 2
    LinkedListQueue<Node*> q;
    q.Enqueue(root);
    int depth = 0;

    while (!q.IsEmpty()) {
        depth++;
        int level_count = q.GetSize();
        for (int i = 0; i < level_count; i++) {
            Node* node = q.Dequeue();
            if (node->left) q.Enqueue(node->left);
            if (node->right) q.Enqueue(node->right);
        }
    }
    return depth;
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
    cout << MaxDepthBFS(b.GetRoot()) << endl;
}