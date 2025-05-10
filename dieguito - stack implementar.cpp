
//void push(int val) pushea el elemento al stack
//void pop() remueve el elemento en la cima del stack
//int top() obtiene el elemento de la cima, si no hay cima entonces retornar -1
//int getMin() obtiene el minimo elemento del stack
//int print() imprime el stack

//Se puene usar variables auxiliares para iterar a traves del stack
//No vale pasar los elemntos a un nuevo array

#include <iostream>
#include <stack>

struct stack_node {
    int val;
    stack_node* next;
    stack_node(int v, stack_node* n = nullptr) {
        val = v;
        next = n;
    }
};


class m_stack
{
public:
    stack_node* head = nullptr;
    stack_node* topp = nullptr;

    void push(int val)
    {
        if (!head) {
            head = new stack_node(val);
            topp = head;
        }
        else {
            topp->next = new stack_node(val);
            topp = topp->next;
        }

    }

    void pop()
    {
        if (!head) 
            return;
        else if (head != topp) {
            stack_node* temp = head;
            for (; temp->next != topp; temp = temp->next);
            delete topp;
            topp = temp;
            temp->next = nullptr;
        }
        else {
            delete topp;
            head = topp =  nullptr;
            return;

        }
    }

    void top()
    {
        if(topp) std::cout << "top: " << topp->val << std::endl;
        else std::cout << "top: -1" << std::endl;

        //if(topp) return topp->val;
        //else return -1;
    }

    int get_min()
    {
        if(!topp) return -1;
        stack_node* temp = head;
        int min = head->val;
        for (; temp->next; temp = temp->next) {
            if (min > temp->val) {
                min = temp->val;
            }
        }
        return min;
    }

    void print()
    {
        std::cout << "stack: ";
        for (stack_node* i = head; i; i = i->next) {
            std::cout << i->val << " ";
        }
        std::cout << std::endl;
    }
};

///////////////////////////////////////////////////////////////////////////////////

template <class T, class O = m_stack>
class stack_adaptor {
    O adaptor;
public:
    void push(T x) { adaptor.push(x); }
    void pop() { adaptor.pop(); }
    void top() { adaptor.top(); }
    int get_min() { return adaptor.get_min(); }
    void print() { adaptor.print(); }
};

///////////////////////////////////////////////////////////////////////////////////


int main()
{
    stack_adaptor<int> test;

    test.push(12);
    test.push(32);
    test.push(1);
    test.push(9);
    test.push(20);
    test.push(7);

    test.print();

    test.top();

    std::cout << "Minimo: " << test.get_min() << "\n";

    test.pop();
    test.print();
    test.top();

    test.pop();
    test.print();
    test.top();

    test.pop();
    test.print();

    test.pop();
    test.print();
    std::cout << "Minimo: " << test.get_min() << "\n";

    test.pop();
    test.pop();
    test.print();
    test.top();

}
