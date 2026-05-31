#pragma once
#include <iostream>
#include <string>
using namespace std;

template <class T>
class clsDblLinkedList
{
public:
    
    class Node
    {
    public:
        T value = {}; // default value for any type
        Node* next = NULL;
        Node* prev = NULL;
    };

protected:

    Node* head = NULL;
    int _size = 0;

public:

    bool IsEmpty()
    {
        return _size == 0;
    }

    // read only property size
    int size()
    {
        return this->_size;
    }
    
    void InsertAtBeginning(T value) // 4 byte
    {
        /*
            1-Create a new node with the desired value.
            2-Set the next pointer of the new node to the current head of the list.
            3-Set the previous pointer of the current head to the new node.
            4-Set the new node as the new head of the list.
        */


        Node * newNode = new Node;

        newNode->value = value;
        newNode->next = head;
        newNode->prev = NULL;

        if (head != NULL)
        {
            // head is not null so it will conncect with the new node
            head->prev = newNode;
        }

        head = newNode;
        _size++;
    }

    void PrintList()
    {
        // temp head
        Node* Current = head;

        cout << "\nCurrent list:\n";
        if (Current != NULL)
            cout << "NULL <--> ";

        while (Current != NULL)
        {
            cout << Current->value << " <--> ";
            Current = Current->next;
        }

        if (Current == NULL)
        {
            cout << "NULL\n";
        }

    }

    Node * Find(T value)
    {
        // here create new pointer to assign to head 
        // because we don't want to change head pointer
        Node* Current = head;

        while (Current != NULL && Current->value != value)
        {
            Current = Current->next;
        }

        // if it's equals null this mean we reach to null and not found
        return Current;
    }

    void InsertAfter(Node* current, T value)
    {
        if (current == NULL)
        {
            return;
        }

        Node* newNode = new Node;

        newNode->value = value;
        newNode->next = current->next;
        newNode->prev = current;

        if (current->next != NULL)
        {
            current->next->prev = newNode;
        }

        current->next = newNode;
        _size++;
    }

    void InsertAtEnd(T value)
    {
        Node* newnode = new Node;
        newnode->value = value;
        newnode->next = nullptr;

        if (head == nullptr)
        {
            newnode->prev = nullptr;
            head = newnode;
        }
        else
        {

            Node* current = head;

            while (current->next != nullptr)
            {
                current = current->next;
            }

            current->next = newnode;
            newnode->prev = current;

        }
        _size++;
    }

    void DeleteNode(Node*& NodeToDelete)
    {
        // case head it's only in list
        // case if we out loop and not found
        // case if we fount in first node and not have before or after
        // case if head is not have adress -

        if (head == nullptr || NodeToDelete == nullptr)
        {
            return;
        }

        if (head == NodeToDelete)
        {
            head = head->next;
        }

        // we here in current node
        if (NodeToDelete->next != nullptr)
        {
            NodeToDelete->next->prev = NodeToDelete->prev;
        }

        // null 1 2 null
        if (NodeToDelete->prev != nullptr)
        {
            NodeToDelete->prev->next = NodeToDelete->next;
        }

        delete NodeToDelete;
        NodeToDelete = nullptr; // because it's by reference
        _size--;
    }

    void DeleteFirstNode()
    {
        // time complixty O(1) constant
        if (head == NULL)
        {
            return;
        }

        // catch old node adress
        Node* old_node = head;

        // move node one step
        head = head->next;

        // check head to provide compile error
        if (head != NULL)
        {
            head->prev = NULL;
        }

        delete old_node;
        _size--;
    }

    void DeleteLastNode()
    {
        if (head == NULL)
        {
            return;
        }

        if (head->next == NULL)
        {
            delete head;
            head = NULL;
            _size--;
            return;
        }

        Node* beforeLastNode = head;

        while (beforeLastNode->next->next != nullptr)
        {
            beforeLastNode = beforeLastNode->next;
        }

        Node* temp = beforeLastNode->next;
        beforeLastNode->next = nullptr;
        delete temp;
        _size--;
    }

    void clear()
    {
        // here we will delete head and update location
        // also the size will decrease to be 0 at end
        while (!IsEmpty())
        {
            DeleteFirstNode();
        }
    }

    void reverse()
    {
        Node* temp = NULL;
        while (head != NULL)
        {
            // swap adresses
            temp = head->prev;
            head->prev = head->next;
            head->next = temp;

            if (head->prev == NULL)
            {
                return;
            }
                
            // traverse to prev that equal next adress
            head = head->prev;
        }
    }

    Node* GetNode(int index)
    {
        // opimize if index bigger than size or equal
        if (index >= _size || index < 0)
        {
            return NULL;
        }

        // if we reach here this mean it's in list
        Node* Current = head;
        int counter = 0;

        while (Current != NULL)
        {
            if (counter == index)
            {
                return Current;
            }
            Current = Current->next;
            counter++;
        }

        
        return NULL;
    }

    T GetItem(int index)
    {
        // we define value by default {} mean 0 or ""
        Node* N = GetNode(index);
        // will return garbage value from memory
        return (N != nullptr ? N->value : T{});
    }

    bool UpdateItem(int index, T NewValue)
    {
        Node * currentValue = GetNode(index);
        if (currentValue != NULL) // Or NULL
        {
            // this mean current value was found
            currentValue->value = NewValue;
            return true;
        }
        else
            return false;
    }

    bool InsertAfter(int index, T value)
    {
        Node* currentNode = GetNode(index);
        if (currentNode != nullptr)
        {
            InsertAfter(currentNode, value);
            return true;
        }
        else
            return false;
    }
};
