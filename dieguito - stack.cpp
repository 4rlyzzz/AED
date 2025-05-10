//void push(int val) pushea el elemento al stack
//void pop() remueve el elemento en la cima del stack
//int top() obtiene el elemento de la cima, si no hay cima entonces retornar -1
//int getMin() obtiene el minimo elemento del stack
//int print() imprime el stack

//Se puene usar variables auxiliares para iterar a traves del stack
//No vale pasar los elemntos a un nuevo array

#include <iostream>
#include <stack>

class m_stack
{
public:
    std::stack<int> stack;

    void push(int val)
    {
        stack.push(val);
    }

    void pop()
    {
        if (!stack.empty()) stack.pop();
    }

    void top()
    {
        if (!stack.empty()) stack.top();
    }

    int get_min()
    {
        if(stack.empty()) return -1;
        std::stack<int>aux;

        int tam = stack.size();
        int min_val = stack.top();

        for (int i = 0; i < tam; i++) {
            int val_top = stack.top();
            if (min_val < val_top) {
                min_val = val_top;
            }
            aux.push(val_top);
            stack.pop();
        }

        int tam2 = aux.size();
        for (int i = 0; i < tam2; i++) {
            int x = aux.top();
            stack.push(x);
            aux.pop();
        }
        return min_val;
    }

    void print()
    {
        std::stack<int>aux;

        int tam = stack.size();

        for (int i = 0; i < tam; i++) {
            int x = stack.top();
            std::cout << x << " ";
            aux.push(x);
            stack.pop();
        }
        std::cout << std::endl;

        int tam2 = aux.size();
        for (int i = 0; i < tam2; i++) {
            int x = aux.top();
            stack.push(x);
            aux.pop();
        }
    }
};


int main()
{
    m_stack test;

    test.push(12);
    test.push(32);
    test.push(1);
    test.push(9);
    test.push(20);
    test.push(7);

    test.print();
    std::cout << "Minimo: " << test.get_min() << "\n";

    test.pop();
    test.print();

    test.pop();
    test.print();

    test.pop();
    test.print();

    test.pop();
    test.print();
    std::cout << "Minimo: " << test.get_min() << "\n";
}
