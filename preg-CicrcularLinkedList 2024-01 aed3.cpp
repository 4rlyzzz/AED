/*
En el siguiente código implementa el método ADD y DEL de la clase CircularLinkedList que es una lista circular ordenada.
*/

// CicrcularLinkedList.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.

#include <iostream>

using namespace std;

class node
{
public:
    int data;
    node* next;

    //node(int d, node*n = nullptr): data(d), next(n) {}
};

class CircularLinkedList
{
    node* head = NULL;
public:
    bool into = true;

    bool find(node**& q, int v) {
        for (q = &head; *q && ((*q)->data < v) && (*q)->next != head; q = &((*q)->next));

        if ((*q)->next == head && ((*q)->data < v) && into == true)
            q = &((*q)->next);

        return *q && (*q)->data == v;
    }

    void add(int value)
    {
        into = true;
        node** p;

        node* new_node = new node;
        new_node->data = value;

        if (head == nullptr) { // primer nodo
            head = new_node;
            new_node->next = head;
        }

        if (find(p, value)) return;

        if ((*p) == head) { // ultimo
            node* temp = head;

            for (; temp->next != head;temp = temp->next);
            
            new_node->next = head;
            *p = new_node;

            if(*p == head) temp->next = head;
        }
        else {
            node* temp = head;
            if (*p == head) {
                for (; temp->next != head; 
                    temp = temp->next);
            }

            new_node->next = *p;
            *p = new_node;
            if(*p == head) temp->next = head;

        }
        

    }

    void del(int value)
    {
        into = false;

        node** p;
        if (!find(p, value)) return;

        node* temp = *p;
        if (temp->next == temp) { // unico nodo
            head = nullptr;
            delete temp;
            return;
        }
        if (*p == head) { // nodo de la cabeza
            node* t = head;
            for (; t->next != head; t = t->next);
            *p = (*p)->next;
            t->next = head;
            delete temp;
            return;
        }
        else {
            *p = (*p)->next;
            delete temp;
        }
    }

    void print()
    {
        int cont = 0;
        node* ptr = head;
        cout << "head->";
        while (head && cont < 1)
        {
            cout << ptr->data << " -> ";
            ptr = ptr->next;
            if (ptr == head) cont++;
        }
        if (head) cout << ptr->data;
        cout << " <- head \n ";

    }
};

int main()
{
    int ADD[10] = { 2,4,6,8,10,1,3,5,7,9 };
    int DEL[10] = { 9,7,5,3,1,10,8,6,4,2 };
    CircularLinkedList CLL;
    for (int i = 0; i < 10; i++)
    {
        cout << "ADD " << ADD[i] << endl;
        CLL.add(ADD[i]);
        CLL.print();
    }
    std::cout << "\n\n";
    for (int i = 0; i < 10; i++)
    {
        cout << "DEL " << DEL[i] << endl;
        CLL.del(DEL[i]);
        CLL.print();
    }
}