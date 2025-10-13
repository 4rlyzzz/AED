#include <iostream>

class VectorDeque {
public:
    // Constructor con capacidad inicial de 5
    VectorDeque(int initial_capacity = 5) {
        capacity = initial_capacity;
        data = new int[capacity];
        front_index = nullptr;
        back_index = nullptr;
        element_count = 0;
    }

    ~VectorDeque() {
        delete[] data;
    }

    int middle(int tam) {
        return tam / 2;
    }

    void push_front(int x) {
        if (!front_index) { // primer elemento
            int mid = middle(capacity);
            front_index = back_index = data + mid;
            
            *front_index = x;
        }
        else { // ya hay elementos
            if (front_index == data) { // resize
                resize();
            }
            front_index--;
            *front_index = x;
        }
        element_count++;
    }

    void push_back(int x) {
        if (!back_index) { // primer elemento
            int mid = middle(capacity);
            front_index = back_index = data + mid;

            *back_index = x;
        }
        else { // ya hay elementos
            if (back_index == data + capacity - 1) { // resize
                resize();
            }
            back_index++;
            *back_index = x;
        }
        element_count++;
    }

    void resize() {
        int tam_data = capacity * 2;
        int* new_data = new int[tam_data];
        int new_mid = middle(tam_data - element_count);
        int temp = new_mid;

        for (int* i = front_index; i <= back_index; i++, new_mid++) {
            new_data[new_mid] = *i;
        }

        front_index = new_data + temp;
        back_index = front_index + element_count - 1;

        delete[] data;
        data = new_data;
        capacity = tam_data;
    }

    void pop_front() {
        front_index++;
        element_count--;
    }

    void pop_back() {
        back_index--;
        element_count--;
    }

    int& operator[](int i)
    {
        i = i + (front_index - data);
        return data[i];
    }

    void print() {
        for (int* i = front_index; i <= back_index; i++) {
            std::cout << *i << " ";
        }
        std::cout << "\n\n";
    }

private:
    int* data;                // Puntero al array de datos
    int capacity;             // Capacidad total del vector
    int* front_index;          // Índice, o puntero, del primer elemento
    int* back_index;           // Índice, o puntero, del último elemento
    int element_count;        // Número de elementos

};

int main() {
    VectorDeque dq;

    // Inserta elementos
    dq.push_back(10);
    dq.push_front(5);
    dq.push_back(15);
    dq.push_front(1);
    dq.print();  // Debería mostrar: 1 5 10 15

    // Prueba del operador []
    std::cout << "Accediendo mediante operator[]: ";
    for (int i = 0; i < 4; i++) {
        std::cout << dq[i] << " ";
    }
    std::cout << std::endl;

    // Modificación mediante operator[]
    dq[0] = 100;  // Modificar el primer elemento
    dq[3] = 300;  // Modificar el último elemento
    std::cout << "Después de modificar: ";
    dq.print();   // Debería mostrar: 100 5 10 300

    // Prueba de redimensionamiento
    for (int i = 0; i < 10; i++) {
        dq.push_front(i * 10);
        dq.push_back(i * 100);
    }
    dq.print();

    // Acceso después del redimensionamiento
    std::cout << "Elemento en el índice 5: " << dq[5] << std::endl;
    std::cout << "Elemento en el índice 15: " << dq[15] << std::endl;

    // Prueba de eliminación
    for (int i = 0; i < 5; i++) {
        dq.pop_front();
        dq.pop_back();
    }
    dq.print();

    return 0;
}