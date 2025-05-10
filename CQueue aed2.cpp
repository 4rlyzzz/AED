
//void push(int val) pushea el elemento
//void pop() remueve el primer elemento
//int top() obtiene el elemento de la cima, si no hay cima entonces retornar -1
//int getMin() obtiene el minimo elemento
//int print() imprime el stack

//Se puene usar variables auxiliares para iterar a traves del stack
//No vale pasar los elemntos a un nuevo array

#include <iostream>
#include <stack>

struct queue_node {
    int val;
    queue_node* next;
    queue_node(int v, queue_node* n = nullptr) {
        val = v;
        next = n;
    }
};


class m_queue
{
public:
    queue_node* head = nullptr;
    queue_node* tail = nullptr;

    void push(int val)
    {
        if (!head) {
            head = new queue_node(val);
            tail = head;
        }
        else {
            tail->next = new queue_node(val);
            tail = tail->next;
        }
    }

    void pop()
    {
        queue_node* temp;
        if (head == tail) {
            delete tail;
            tail = head = nullptr;
        }
        else {
            temp = head->next;
            delete head;
            head = temp;
        }
    }

    void top()
    {
        if (head) std::cout << "tail: " << tail->val << std::endl;
        else std::cout << "tail:  - 1" << std::endl;
    }

    int get_min()
    {
        if (!head) return -1;
        queue_node* temp = head;
        int min = head->val;
        for (; temp; temp = temp->next) {
            if (min > temp->val) {
                min = temp->val;
            }
        }
        return min;
    }

    int get_max()
    {
        if (!head) return -1;
        queue_node* temp = head;
        int max = head->val;
        for (; temp; temp = temp->next) {
            if (max < temp->val) {
                max = temp->val;
            }
        }
        return max;
    }

    void print()
    {
        std::cout << "queue: ";
        for (queue_node* i = head; i; i = i->next) {
            std::cout << i->val << " ";
        }
        std::cout << std::endl;
    }
};


int main()
{
    m_queue test;

    test.push(12);
    test.push(32);
    test.push(1);
    test.push(9);
    test.push(20);
    test.push(7);

    test.print();

    test.top();

    std::cout << "Minimo: " << test.get_min() << "\n";
    std::cout << "Maximo: " << test.get_max() << "\n";

    test.pop();
    test.print();

    test.push(30);
    test.print();
    test.top();

    std::cout << "Maximo: " << test.get_max() << "\n";

    test.pop();
    test.print();
    test.top();

    test.pop();
    test.print();

    test.pop();
    test.print();
    std::cout << "Maximo: " << test.get_max() << "\n";
    std::cout << "Minimo: " << test.get_min() << "\n";

    test.pop();
    test.pop();
    test.print();
    test.top();

}
