#include <iostream>

template <class T>
struct Deque {
    T** map = nullptr;
    T** ini_map = nullptr;
    T** fin_map = nullptr;
    int size_map = 3;

    T* ini_arr = nullptr;
    T* fin_arr = nullptr;
    int size_vec = 2;

    Deque() {
        map = new T* [size_map];
    }

    int middle(int tam) {
        return tam / 2;
    }
    void expand_map() {
        size_map = size_map * 2;
        T** new_map = new T * [size_map];
        int dif = fin_map - ini_map;

        int new_mid_map = middle( size_map - (dif + 1) );  
                  // nuevo medio = ###/2 -> size_map - cant_element -> cant elementos: fin_map - ini_map + 1
        for (int i=0; i < (fin_arr - ini_arr + 1); i++) {
            *(new_map + new_mid_map + i) = *(ini_map + i);
        }
        ini_map = new_map + new_mid_map;
        fin_map = ini_map + dif;

        delete[] map;
        map = new_map;
    }

    void expand_map_dieguito() {
        size_map = size_map * 2;
        T** new_map = new T * [size_map];

        int new_mid_map = middle(size_map - (fin_map - ini_map + 1));
        // nuevo medio = ###/2 -> size_map - cant_element -> cant elementos: fin_map - ini_map + 1

        T** nose = new_map + new_mid_map;

        for (T** it = ini_map; it <= fin_map; it++, nose++)
            *nose = *it;

        ini_map = new_map + new_mid_map;
        fin_map = nose;

        delete[]map;
        map = new_map;
    }

    void print() {
        for (T** ptr = ini_map; ptr <= fin_map; ptr++) {
            for (int i = 0; i < size_vec; i++) {
                std::cout << *(*ptr + i) << ",";
            }
            std::cout << "  +   ";
        }
        std::cout << std::endl;
    }

    void push_front(int val);
    void push_back(int val);
    void pop_back();
    void pop_front();
    T& operator[](int index);
};
template <class T>
void Deque<T>::push_back(int val) {
    if (!fin_arr) { // primer elemento
        int mid_map = middle(size_map);
        int mid_vec = middle(size_vec);
        map[mid_map] = new T[size_vec];
        ini_map = fin_map = map + mid_map;
        ini_arr = fin_arr = *ini_map + mid_vec;

        *fin_arr = val;
    }
    else { // ya existen elementos
        if (fin_map == map + size_map - 1 && fin_arr == fin_map[size_vec - 1]) { // si el map se lleno
            expand_map();
        }   
        if (fin_arr == *fin_map + size_vec - 1) { // si el vector se lleno
            fin_map++;
            *fin_map = new T[size_vec];
            fin_arr = *fin_map;
            *fin_arr = val;
        }
        else { // si hay espacio en ambos
            fin_arr++;
            *fin_arr = val;
        }
    }
}

template<class T>
void Deque<T>::push_front(int val) {
    if (!ini_arr) { // primer elemento
        int mid_map = middle(size_map);
        int mid_vec = middle(size_vec);
        map[mid_map] = new T[size_vec];
        ini_map = fin_map = map + mid_map;
        ini_arr = fin_arr = *ini_map + mid_vec;

        *ini_arr = val;
    }
    else { // ya existen elementos
        if (ini_map == map && ini_arr == *ini_map) { // si el map se lleno
            expand_map();
        }
        if (ini_arr == *ini_map) { // si el vector se lleno
            ini_map--;
            *ini_map = new T[size_vec];
            ini_arr = *ini_map + size_vec - 1;
            *ini_arr = val;
        }
        else { // si hay espacio en ambos
            ini_arr--;
            *ini_arr = val;
        }
    }
}

template<class T>
void Deque<T>::pop_back() {
    if (fin_arr == *fin_map) { // si es el ultimo elemento del nodo
        T* temp = *fin_map;
        fin_map--;
        fin_arr = *fin_map + size_vec - 1;
        delete[] temp;
    }
    else {
        //*fin_arr = 0;
        fin_arr--;
    }
}

template<class T>
void Deque<T>::pop_front() {
    if (ini_arr == *ini_map + size_vec - 1) { // si es el ultimo elemento del nodo
        T* temp = *ini_map;
        ini_map++;
        ini_arr = *ini_map;
        delete[] temp;
    }
    else {
        //*ini_arr = 0;
        ini_arr++;
    }
}

template<class T>
T& Deque<T>:: operator[](int index) {
    index = index + (ini_arr - *ini_map);
    int map_index = index / size_vec;
    int vec_index = index % size_vec;
    return ini_map[map_index][vec_index];
}

int main()
{
    Deque<int> d;
    d.push_back(5);
    d.print();
    d.push_back(6);
    d.print();
    d.push_back(9);
    d.print();
    d.push_back(11);
    d.print();

    d.push_front(99);
    d.print();
    d.push_front(1);
    d.print();
    d.push_front(77);
    d.print();

    d.push_back(15);
    d.print();
    d.push_back(4);
    d.print();


    std::cout << "\n\n\n";
    std::cout << "Elemento en el índice 0: " << d[0] << std::endl;   // Debería imprimir 77
    std::cout << "Elemento en el índice 3: " << d[3] << std::endl;   // Debería imprimir 11
    std::cout << "Elemento en el índice 6: " << d[6] << std::endl;   // Debería imprimir 6
    std::cout << "Elemento en el índice 8: " << d[8] << std::endl; // Debería imprimir 4
    d.print();

    std::cout << "\n\n\n";
    std::cout << "Elemento en el índice 3 antes de editar: " << d[3] << std::endl; // Imprime 11
    d[3] = 42; // Cambia el valor en el índice 3 a 42
    std::cout << "Elemento en el índice 3 después de editar: " << d[3] << std::endl; // Imprime 42
    d.print();

}