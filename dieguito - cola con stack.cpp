#include <iostream>
#include <stack>

//Puedes usar stacks auxiliares, y variables auxiliares, no vale copiar el stack a un array
//Si haces pop_value(int value) en una cola vacía, debe imprimir un mensaje como "Queue is empty" o "Cola vacía"
struct m_queue
{
    std::stack<int> stack;
    std::stack<int> stack_auxiliar;;
    int size;

    m_queue() : stack(), stack_auxiliar(), size(0) {}

    void add(int in_number)
    {
        stack.push(in_number);
        size++;
    }

    void pop_value(int value)
    {
        for (int i = 0; i < size; i++) {
            int val_top = stack.top();
            if (val_top == value) {
                stack.pop();
                size--;
            }
            else {
                stack_auxiliar.push(val_top);
                stack.pop();
            }
        }

        int tam_aux = stack_auxiliar.size();
        for (int i = 0; i < tam_aux; i++) {
            int val_top_aux = stack_auxiliar.top();
            stack.push(val_top_aux);
            stack_auxiliar.pop();
        }
    }

    void print()
    {
        for (int i = 0; i < size; i++) {
            int val_top = stack.top();
            std::cout << val_top << " ";
            stack_auxiliar.push(val_top);
            stack.pop();
        }
        std::cout << std::endl;

        int tam_aux = stack_auxiliar.size();
        for (int i = 0; i < tam_aux; i++) {
            int val_top_aux = stack_auxiliar.top();
            stack.push(val_top_aux);
            stack_auxiliar.pop();
        }
    }
};


int main()
{
    int v = 12;
    m_queue queue;
    //ADD
    queue.add(12);
    queue.add(11);
    queue.add(13);
    queue.add(10);
    queue.add(12);

    //PRINT
    queue.print();

    //POP
    queue.pop_value(v);
    queue.pop_value(v);
    queue.pop_value(v);

    queue.pop_value(v);

    //PRINT
    queue.print();
}
