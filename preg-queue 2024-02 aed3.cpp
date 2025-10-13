/*
Considere el siguiente programa (preg_queue). Se requiere implementar una clase llamada CSortedQueue, que es una fila ordenada de elementos.
- Esta fila puede admitir elementos repetidos
- Utilice para esto únicamente una adaptación de la clase std::queue
- Solo se puede utilizar una instancia de std::queue, en todo el programa
- No se puede utilizar otras estructuras adicionales
- Se pueden utilizar variables adicionales, o funciones, en la clase CSortedQueue
- frontx() debe retornar siempre el menor elemento de la fila
- popx() debe eliminar el menor elemento de la fila
- pushx(int x) debe insertar x, en orden
- remx(int x), debe eliminar todos los elementos iguales a x
- printx(), debe imprimir en una nueva línea todos los elementos de la fila
*/

#include <iostream>
#include <queue>

class CSortedQueue
{
public:
    void pushx(int x);
    void popx();
    int frontx();
    void remx(int x);
    void printx();
    std::queue<int> q;

    int min = INT_MAX;
};

void CSortedQueue::pushx(int x)
{
    while (!q.empty()) {
        if (q.front() <= x) {
            q.push(q.front());
            q.pop();
            continue;
        }
        else {
            q.push(x);
            if (x < min) min = x;
        }
        while (q.front() != min) {
            q.push(q.front());
            q.pop();
        }
        return;
    }
    if (q.empty()) q.push(x);
}

void CSortedQueue::popx()
{
    q.pop();
}

int CSortedQueue::frontx()
{
    if (q.empty()) 
        return 0;
    else 
        return q.front();
}

void CSortedQueue::remx(int x)
{
    for (int i = 0; i < q.size(); i++) {
        if (q.front() == x) {
            q.pop();
        }
        else{
            int o = q.front();
            q.pop();
            q.push(o);
        }
    }
}

void CSortedQueue::printx()
{
    std::cout << "\n";
    for (int i = 0; i < q.size(); i++) {
        std::cout << q.front() << " ";
        
        int o = q.front();
        q.pop();
        q.push(o);
    }
    std::cout << "\n";
}

int main()
{
    CSortedQueue sq;
    sq.pushx(51); sq.printx();
    sq.pushx(23); sq.printx();
    sq.pushx(40); sq.printx();
    sq.pushx(12); sq.printx();
    sq.pushx(30); sq.printx();
    sq.pushx(5);  sq.printx();
    sq.pushx(40); sq.printx();
    sq.pushx(18); sq.printx();
    std::cout << "\n\n";
    sq.remx(40);  sq.printx();
    sq.remx(23);  sq.printx();
    sq.remx(12);  sq.printx();
    sq.remx(5);  sq.printx();

    std::cout << "\nfront => " << sq.frontx(); sq.popx();
    std::cout << "\nfront => " << sq.frontx(); sq.popx();
    sq.printx();
}

