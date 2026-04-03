#include <iostream>

// Primero, implementa una lista enlazada simple
struct Node
{
    Node* next;
    int val;

    Node(int v, Node* n = nullptr) : next(n), val(v) {}
};

class SinglyLinkedList
{
public:
    Node* tail = nullptr;
    Node* head = nullptr;

    void push(int v) {
        if (head == nullptr) {
            head = new Node(v);
            tail = head;
        }
        else {
            tail->next = new Node(v);
            tail = tail->next;
        }
    }

    void pop() {
        Node* temp = tail;
        if (head == tail) {
            delete temp;
            head = nullptr;
        }
        else {
            Node* i = head;
            for (; i->next != tail; i = i->next);
            delete temp;
            tail = i;
            tail->next = nullptr;
        }
    }

    int& top() {
        return tail->val;
    }

    bool empty() {
        if (head == nullptr) return true;
        else return false;
    }

    void print() {
        std::cout << "HEAD->";
        for (Node* i = head; i; i = i->next) {
            std::cout << i->val << "->";
        }
        std::cout << "NULL\n";
    }

};

// Ahora, crea un adaptador de Stack usando tu lista enlazada
class Stack
{
public:
    // Debes implementar estas funciones
    void push(int x)
    {
        // Inserta el elemento x en la parte superior de la pila
        list.push(x);
    }

    void pop()
    {
        // Elimina el elemento superior de la pila
        list.pop();
    }

    int& top()
    {
        // Devuelve una referencia al elemento superior de la pila
        return list.top();
    }

    bool empty()
    {
        // Devuelve true si la pila está vacía, false en caso contrario
        return list.empty();
    }

    // Función auxiliar para depuración
    void print()
    {
        // Aqui llamar al print de la lista enlazada
        list.print();
    }

private:
    // Debes usar tu lista enlazada como almacenamiento interno
    SinglyLinkedList list;
};

int main()
{
    // Pruebas del stack
    Stack stack;

    // Prueba 1: Inserción de elementos
    std::cout << "Prueba 1: Insertando elementos" << std::endl;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    std::cout << "Stack: ";
    stack.print();

    // Prueba 2: Acceso al elemento superior
    std::cout << "\nPrueba 2: Elemento superior" << std::endl;
    std::cout << "Top: " << stack.top() << std::endl;

    // Prueba 3: Eliminación de elementos
    std::cout << "\nPrueba 3: Eliminando elementos" << std::endl;
    stack.pop();
    std::cout << "Después de pop: ";
    stack.print();
    std::cout << "Nuevo top: " << stack.top() << std::endl;

    // Prueba 4: Verificación de pila vacía
    std::cout << "\nPrueba 4: Verificación de pila vacía" << std::endl;
    std::cout << "¿Está vacía? " << (stack.empty() ? "Sí" : "No") << std::endl;

    // Prueba 5: Vaciado completo de la pila
    std::cout << "\nPrueba 5: Vaciado completo" << std::endl;
    stack.pop(); // Queda un elemento
    stack.pop(); // Queda vacía
    std::cout << "Después de vaciar: ";
    stack.print();
    std::cout << "¿Está vacía? " << (stack.empty() ? "Sí" : "No") << std::endl;

    // Prueba 6: Operaciones adicionales
    std::cout << "\nPrueba 6: Operaciones adicionales" << std::endl;
    for (int i = 1; i <= 5; i++)
    {
        stack.push(i * 10);
    }
    std::cout << "Después de insertar 5 elementos: ";
    stack.print();

    return 0;
}
