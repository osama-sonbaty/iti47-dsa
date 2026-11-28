/*
Day1 - LinkedList:
// 1- insert node after given node
    void InsertAfter(int data, int afterData); 
// 2- insert node before given node	
    void InsertBefore(int data, int beforeData); 
// 3- get number of nodes 	
    int GetCount();	
// 4- get data in the given 
4.a- int GetDataByIndex(int index);	
    //mylist.GetDataByIndex(0)
    //mylist.GetDataByIndex(1)
    //mylist.GetDataByIndex(2)
4.b- Overloading Operator for [] 
    mylist[0]
    mylist[1]
*/

#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

class Node
{
public:
    int value;
    Node* next = NULL;
    Node* prev = NULL;

    Node(int value)
    {
        this -> value = value;
    }
};

class LinkedList
{
private:
    Node* head;
    Node* tail;
    int size = 0;

    Node* FindNodeByValue(int value)
    {
        Node* curr = head;

        while (curr != NULL)
        {
            if (curr -> value == value) break;
            curr = curr -> next;
        }
        return curr;
    }
    
public:
    LinkedList() {head = tail = NULL;}
    LinkedList(int value)
    {
        head = new Node(value);
        tail = head;
        size = 1;
    }
    ~LinkedList()
    {
        Node* curr = head;
        Node* old;
        while (curr != NULL)
        {
            old = curr;
            curr = curr -> next;
            delete old;
        }
    }

    void Add(int value)
    {
        Node* node = new Node(value);

        if (head == NULL)
        {
            head = tail = node;
        }
        else
        {
            tail -> next = node;
            node -> prev = tail;
            tail = node;
        }
        size++;
    }

    void Display()
    {
        Node* current = head;

        if (current == NULL)
        {
            cout << "Empty List" << endl;
            return;
        }
        
        while (current != NULL)
        {
            cout << current -> value << "\t";
            current = current -> next;
        }
    }


    // 1- insert node after given node
    void InsertAfter(int data, int afterData)
    {
        Node* beforeNode = FindNodeByValue(data);
        if (beforeNode == NULL)
            throw runtime_error("Node with value " + to_string(data) + " not found.");

        Node* afterNode = beforeNode -> next;
        Node* newNode = new Node(afterData);

        // update tail if this is the last element
        if (beforeNode == tail) tail = newNode;

        beforeNode -> next = newNode;
        newNode -> prev = beforeNode;
        newNode -> next = afterNode;
        if (afterNode != NULL) afterNode -> prev = newNode;
        size++;
    }

    // 2- insert node before given node	
    void InsertBefore(int data, int beforeData)
    {
        Node* afterNode = FindNodeByValue(data);
        if (afterNode == NULL)
            throw runtime_error("Node with value " + to_string(data) + " not found.");

        Node* beforeNode = afterNode -> prev;
        Node* newNode = new Node(beforeData);

        // update head if this is the last element
        if (afterNode == head) head = newNode;

        if (beforeNode != NULL) beforeNode -> next = newNode;
        newNode -> prev = beforeNode;
        newNode -> next = afterNode;
        afterNode -> prev = newNode;
        size++;
    }

    // 3- get number of nodes 	
    int GetCount()
    {
        return size;
    }

    // 4a
    int GetDataByIndex(int index)
    {
        if (index < 0 || index >= size)
            throw runtime_error("Index " + to_string(index) + " out of range.");

        Node* curr = head;
        for (int i = 0; i < index; i++)
        {
            curr = curr -> next;
        }
        return curr -> value;
    }

    // 4b
    int operator[](int index)
    {
        return GetDataByIndex(index);
    }
};

int main()
{
    LinkedList l;
    l.Add(1);
    l.Add(2);
    l.Add(3);

    cout << "Initial list:\t\t";
    l.Display();
    cout << endl;

    // 1- InsertAfter: insert 10 after node 1, and 30 after the tail (3)
    l.InsertAfter(1, 10);
    l.InsertAfter(3, 30);
    cout << "After InsertAfter:\t";
    l.Display();
    cout << endl;

    // 2- InsertBefore: insert 0 before the head (1), and 20 before node 3
    l.InsertBefore(1, 0);
    l.InsertBefore(3, 20);
    cout << "After InsertBefore:\t";
    l.Display();
    cout << endl;

    // 3- GetCount
    cout << "Count: " << l.GetCount() << endl;

    // 4.a- GetDataByIndex
    cout << "GetDataByIndex:\t";
    for (int i = 0; i < l.GetCount(); i++)
        cout << l.GetDataByIndex(i) << "\t";
    cout << endl;

    // 4.b- operator[]
    cout << "l[0] = " << l[0] << ", l[1] = " << l[1] << ", l[2] = " << l[2] << endl;
}