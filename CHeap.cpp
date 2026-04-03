#include <iostream>
#include <vector>

// max y min con template, en una sola llamada
// version array, version arbol binario

template<class T>
struct great {
    bool operator()(T a, T b) {
        return a > b;
    }
};

template<class T>
struct less {
    bool operator()(T a, T b) {
        return a < b;
    }
};

template <class T, class O> // O sera less o greater
struct CHeapBin {
    O op;
    std::vector <T> heap;

    void push(T valor) {
        heap.push_back(valor);

        int i = heap.size() - 1;
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (op(heap[i], heap[parent])) { // heap[i] > heap[parent]  |||   <
                std::swap(heap[i], heap[parent]);
            }
            i = parent;
        }
    }

    void pop() {
        int j = 0;
        int tam = heap.size();

        std::swap(heap[0], heap[tam-1]);
        heap.pop_back();

        int child_left = 2 * j + 1;
        int child_right = 2 * j + 2;

        while (child_left < tam-1 && child_right < tam - 1) { // great &&  less
            
            if (op(heap[child_left], heap[child_right])) { // heap[child_left] > heap[child_right]  |||   <
                std::swap(heap[j], heap[child_left]);
                j = child_left;
            }

            else if (op(heap[child_right], heap[child_left])) { // heap[child_right] > heap[child_left]  |||   <
                std::swap(heap[j], heap[child_right]);
                j = child_right;
            }

            child_left = 2 * j + 1;
            child_right = 2 * j + 2;
        }
    }

    void print() {
        for (int x : heap) std::cout << x << " ";
        std::cout << std::endl;
    }
};


template <class T, class O> // O sera less o greater
struct CHeapTer {
    O op;
    std::vector <T> heap;

    void push(T valor) {
        heap.push_back(valor);

        int i = heap.size() - 1;
        while (i > 0) {
            int parent = (i - 1) / 3;
            if (op(heap[i], heap[parent])) { // heap[i] > heap[parent]  |||   <
                std::swap(heap[i], heap[parent]);
            }
            i = parent;
        }
    }

    void pop() {
        int j = 0;
        int tam = heap.size();

        std::swap(heap[0], heap[tam - 1]);
        heap.pop_back();

        int child_left = 3 * j + 1;
        int child_mid = 3 * j + 2;
        int child_right = 3 * j + 3;

        while (child_left < tam - 1 || child_right < tam - 1 || child_mid < tam-1) { // great &&  less

            if ( op(heap[child_left], heap[child_mid]) && op(heap[child_left], heap[child_right]) ) { // heap[child_left] > heap[child_mid]  |||   <
                std::swap(heap[j], heap[child_left]);
                j = child_left;
            }
            else if ( op(heap[child_mid], heap[child_right]) && op(heap[child_mid], heap[child_left]) ) { // heap[child_mid] > heap[child_right]  |||   <
                std::swap(heap[j], heap[child_mid]);
                j = child_mid;
            }
            else if (op(heap[child_right], heap[child_mid]) && op(heap[child_right], heap[child_left])) {
                std::swap(heap[j], heap[child_right]);
                j = child_right;
            }

            child_left = 3 * j + 1;
            child_mid = 3 * j + 2;
            child_right = 3 * j + 3;
        }
    }

    void print() {
        for (int x : heap) std::cout << x << " ";
        std::cout << std::endl;
    }
};

int main()
{
    CHeapBin< int, great<int> > h;
    std::cout << "max heap bin:\n";
    h.push(6);
    h.push(8);
    h.push(2);
    h.push(9);
    h.push(5);
    h.push(4);
    h.push(1);
    h.print();

    h.pop();
    //h.pop();
    h.print();

    CHeapBin< int, less<int> > h2;
    std::cout << "\nmin heap bin:\n";
    h2.push(6);
    h2.push(8);
    h2.push(2);
    h2.push(9);
    h2.push(5);
    h2.push(4);
    h2.push(1);
    h2.print();

    h2.pop();
    //h.pop();
    h2.print();

    CHeapTer< int, great<int> > h3;
    std::cout << "\nmax heap ter:\n";
    std::cout << "\nInserting the elements one by one:\n";
    
    h3.push(30);
    h3.print();  // Imprime después de insertar 30
    
    h3.push(35);
    h3.print();  // Imprime después de insertar 35
    
    h3.push(40);
    h3.print();  // Imprime después de insertar 40
    
    h3.push(50);
    h3.print();  // Imprime después de insertar 50
    
    h3.push(43);
    h3.print();  // Imprime después de insertar 43
    
    h3.push(36);
    h3.print();  // Imprime después de insertar 36
    
    h3.push(60);
    h3.print();  // Imprime después de insertar 60
    
    h3.push(51);
    h3.print();  // Imprime después de insertar 51
    
    h3.push(70);
    h3.print();  // Imprime después de insertar 70
    
    h3.push(90);
    h3.print();  // Imprime después de insertar 90
    
    h3.push(66);
    h3.print();  // Imprime después de insertar 66
    
    h3.push(77);
    h3.print();  // Imprime después de insertar 77
    
    h3.push(23);
    h3.print();  // Imprime después de insertar 23
    
    h3.push(21);
    h3.print();  // Imprime después de insertar 21
    
    h3.push(49);
    h3.print();  // Imprime después de insertar 49
    
    h3.push(88);
    h3.print();  // Imprime después de insertar 88
    
    h3.push(73);
    h3.print();  // Imprime después de insertar 73
    
    // Ahora, realizar 5 operaciones `pop()` uno por uno, imprimiendo el heap después de cada pop:
    
    std::cout << "\nPopping 1st element:\n";
    h3.pop();
    h3.print();  // Imprime después del primer pop
    
    std::cout << "\nPopping 2nd element:\n";
    h3.pop();
    h3.print();  // Imprime después del segundo pop
    
    std::cout << "\nPopping 3rd element:\n";
    h3.pop();
    h3.print();  // Imprime después del tercer pop
    
    std::cout << "\nPopping 4th element:\n";
    h3.pop();
    h3.print();  // Imprime después del cuarto pop
    
    std::cout << "\nPopping 5th element:\n";
    h3.pop();
    h3.print();

}
