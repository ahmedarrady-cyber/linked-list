#pragma once
#include <iostream>
using namespace std;

// here we need to organize this class by seperate the logic and UI interfa
template <typename T>
class Node
{
public:
    T Value{};
    Node* Next = NULL;

    void PrintList(Node<int>* head)
    {
        short Counter = 0;

        while (head != NULL)
        {
            Counter++;
            cout << "number[" << Counter << "]: ";
            cout << head->Value << endl;
            head = head->Next;
        }

    }

    void InsertNodeAtBeginning(Node<int>*& Head, const int& value)
    {
        Node<int>* Node1 = new Node<int>();

        Node1->Value = value;
        Node1->Next = Head;

        Head = Node1;
    }

    Node<int>* Find(Node<int>* head, const int& value)
    {
        while (head != NULL)
        {
            if (head->Value == value)
            {
                return head;
            }
            head = head->Next;
        }
        return NULL;
    }

    void InsertNodeAfter(Node<int>* Prev_Node, const int& Value)
    {
        // this code is O(1)
        if (Prev_Node == NULL) // we will find it int main 
        {
            cout << "\nPrevous Node is Null" << endl;
            return;
        }

        Node<int>* NewNode = new Node<int>();
        NewNode->Value = Value;
        NewNode->Next = Prev_Node->Next;
        Prev_Node->Next = NewNode;
    }

    void InsertAtEnd(Node<int>*& head, int value)
    {
        Node<int>* newNode = new Node<int>;

        newNode->Value = value;
        newNode->Next = NULL;

        if (head == NULL)
        {
            head = newNode;
            return;
        }

        Node<int>* LastNode = head;

        while (LastNode->Next != NULL)
        {
            LastNode = LastNode->Next;
        }

        LastNode->Next = newNode;
    }

    void DeleteNode(Node<int>*& head, int value)
    {
        Node<int>* Current = head, * Prev = head;

        if (Current == NULL)
        {
            return;
        }

        if (Current->Value == value)
        {
            head = head->Next;
            delete Current;
            return;
        }

        while (Current != NULL && Current->Value != value)
        {
            Prev = Current;
            Current = Current->Next;
        }

        if (Current == NULL)
        {
            return;
        }

        Prev->Next = Current->Next;
        delete Current;

    }

    void DeleteFirstNode(Node<int>*& head)
    {
        Node<int>* firstNode = head;
        head = head->Next;
        delete firstNode;
        // NULL
        // 1 2
        // 1
    }

    void DeleteLastNode(Node<int>*& head)
    {
        if (head == NULL)
        {
            return;
        }

        Node<int>* lastNode = head;

        while (lastNode->Next != NULL)
        {
            lastNode = lastNode->Next;
        }

        head = head->Next;
        delete lastNode;
        // NULL
        // 1 2
        // 1
    }


};