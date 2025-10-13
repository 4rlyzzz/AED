/*
Considere el siguiente programa (preg_list). Se trata de una lista doblemente enlazada. El objetivo de esta pregunta es implementar el método llamado 
"spli_list(Node* pivot)". El objetivo de este método, es reordenar de la siguiente manera. 

Todos los elementos menores al valor de pivot deben estar a la izquierda, y todos los elementos mayores al pivot deben quedar a la derecha del pivot. 
El pivot debe quedar en medio de ambos grupos. 
El head y tail, deben mantenerse al inicio (izquierda) y final (derecha) de la lista, respectivamente.
*/

#include <iostream>
#include <stdexcept>

class Node
{
public:
    Node(int value);

    int data;
    Node* next;
    Node* prev;
};

class DoublyLinkedList
{
public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    void push_front(int value);
    void push_back(int value);
    void pop_front();
    void pop_back();
    void print();

    Node* get_head();
    Node* get_tail();

    void split_list(Node* pivot);

    bool into;
    Node* temp_tail = nullptr;

private:
    Node* head;
    Node* tail;
};

Node::Node(int value)
{
    data = value;
    next = 0;
    prev = 0;
}

DoublyLinkedList::DoublyLinkedList()
{
    head = 0;
    tail = 0;
}

DoublyLinkedList::~DoublyLinkedList()
{
    while (head)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

void DoublyLinkedList::push_front(int value)
{
    Node* newNode = new Node(value);
    if (head == 0)
        head = tail = newNode;
    else
    {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
}

void DoublyLinkedList::push_back(int value)
{
    Node* newNode = new Node(value);
    if (tail == 0)
        head = tail = newNode;
    else
    {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
}

void DoublyLinkedList::pop_front()
{
    if (head == 0)
        throw std::runtime_error("The list is empty");

    Node* temp = head;
    head = head->next;
    if (head)
        head->prev = 0;
    else
        tail = 0;
    delete temp;
}

void DoublyLinkedList::pop_back()
{
    if (tail == 0)
        throw std::runtime_error("The list is empty");

    Node* temp = tail;
    tail = tail->prev;
    if (tail)
        tail->next = 0;
    else
        head = 0;
    delete temp;
}

void DoublyLinkedList::print()
{
    Node* current = head;
    while (current)
    {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

Node* DoublyLinkedList::get_head()
{
    into = true;
    return head;
}

Node* DoublyLinkedList::get_tail()
{
    //into = false;
    return tail;
}

void DoublyLinkedList::split_list(Node* pivot)
{
    if (into == true)
    { // pivote el head
        Node* t = head->next;

        while (t->next != nullptr)
        {
            if (t->data < pivot->data)
            {
                Node* t1 = head;
                for (; t1->next != t; t1 = t1->next);

                t1->next = t->next;
                if (t1->next)
                    t1->next->prev = t1;


                t->prev = head->prev;
                if (head->prev)
                    head->prev->next = t;
                t->next = head;
                head->prev = t;

                head = t;
                t = t1->next;

                //temp = t;
            }
            else
                t = t->next;
        }
        into = false;
    }
    else // FORMA 1 -> agregando al ultimo 
    { // pivote el tail
        Node* t = tail->prev;

        while (t->prev != nullptr)
        {
            if (t->data > pivot->data)
            {
                Node* t1 = tail;
                for (; t1->prev != t; t1 = t1->prev);

                t1->prev = t->prev;
                if (t1->prev)
                    t1->prev->next = t1;

                t->next = tail->next;
                ////
                if (tail->next)
                    tail->next->prev = t;
                t->prev = tail;
                tail->next = t;

                tail = t;
                t = t1->prev;

                //temp = t;
            }
            else
                t = t->prev;
        }
        into = true;
    }

    /*
    
    // FORMA 2 -> agregando solo al costado del mismo tail peeero no funciona :D (no se por que)
    else { // pivote el tail
        Node* t = head;

        while (t->next != tail) {
            if (t->data > pivot->data) {
                Node* t1 = tail;
                tail->next = t;
                t->prev = t->next;
                t1 = t1->next;

                Node* t2 = head;
                for (; t2->next != t; t2 = t2->next);

                t->next->prev = t2;

                t1->prev = tail;
                t1->next = nullptr;
                temp_tail = t1;
            }
            else t = t->next;
        }
        if (t->data > pivot->data) {
            Node* t1 = temp_tail;
            temp_tail->next = t;

            Node* t2 = head;
            for (; t2->next != t; t2 = t2->next);

            t->next->prev = t2;

            t2->next = t->next;
            t->next = nullptr;
            t->prev = t1;
        }
    }

    */
}

int main()
{
    DoublyLinkedList l;
    l.push_back(43);    l.push_back(67);    l.push_back(34);
    l.push_back(20);    l.push_back(71);    l.push_back(12);
    l.push_back(61);    l.push_back(77);    l.push_back(68);
    l.push_back(3);     l.push_back(26);    l.push_back(70);
    l.push_back(74);    l.push_back(88);    l.push_back(57);
    l.print();

    l.split_list(l.get_head()); l.print();
    l.split_list(l.get_tail()); l.print();
    l.split_list(l.get_head()); l.print();
    l.split_list(l.get_tail()); l.print();

    return 0;
}
