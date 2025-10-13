#include <iostream>

template< class T>
struct CDeque {
    T** map = nullptr;
    T** ini_map = nullptr;
    T** fin_map = nullptr;
    int size_map;

    T* vec = nullptr;
    T* ini_vec = nullptr;
    T* fin_vec = nullptr;
    int size_vec;

    CDeque(int s_m, int s_v) : size_map(s_m), size_vec(s_v) {
        map = new T * [size_map];
    }

    ~CDeque() {
        for (int i = 0; i < size_map; i++) {
            if (map[i] == nullptr) {
                continue;
                delete[] map[i];
            }
        }
        delete[] map;
    }

    void expand_map() {
        int new_size_map = size_map * 2;
        T** new_map = new T * [new_size_map];

        int dif = fin_map - ini_map;
        
        int new_mid_map = middle(new_size_map - (dif + 1));
        int temp = new_mid_map;

        for (T** i = ini_map; i <= fin_map; i++) {
            *(new_map + new_mid_map) = *i;
            new_mid_map++;
        }

        ini_map = new_map + temp;
        fin_map = ini_map + dif ;
        
        delete[] map;
        map = new_map;
        size_map = new_size_map;
    }

    int middle(int size) {
        return size / 2;
    }

    void push_back(int val) {
        if (!ini_vec) { // primer elemento
            int mid_map = middle(size_map);
            int mid_vec = middle(size_vec);

            map[mid_map] = new T[size_vec];

            ini_map = fin_map = map + mid_map;
            ini_vec = fin_vec = *ini_map + mid_vec;

            *ini_vec = val;
        }
        else { // ya hay elementos
            if (fin_vec == *fin_map + size_vec - 1) { // el vec se lleno?

                if (fin_map == map + size_map - 1) { // el mapa se lleno?
                    expand_map();
                }

                fin_map++;
                *fin_map = new T[size_vec];
                fin_vec = *fin_map;
                *fin_vec = val;
                return;
            }
            fin_vec++;
            *fin_vec = val;
        }
    }

    void push_front(int val) {
        if (!ini_vec) { // primer elemento
            int mid_map = middle(size_map);
            int mid_vec = middle(size_vec);

            map[mid_map] = new T[size_vec];

            ini_map = fin_map = map + mid_map;
            ini_vec = fin_vec = *ini_map + mid_vec;

            *ini_vec = val;
        }
        else {
            if (ini_vec == *ini_map) { // el vec se lleno?

                if (ini_map == map) { // el mapa se lleno?
                    expand_map();
                }

                ini_map--;
                *ini_map = new T[size_vec];
                ini_vec = (*ini_map) + size_vec - 1;
                *ini_vec = val;
                return;
            }
            ini_vec--;
            *ini_vec = val;
        }
    }

    void pop_back() {
        if (fin_vec == *fin_map) { // unico valor -> hay que borrar el vec
            T* temp = *fin_map;
            fin_map--;
            fin_vec = (*fin_map) + size_vec - 1;
            delete[] temp;
        }
        else {
            fin_vec--;
        }
    }

    void pop_front() {
        if (ini_vec == (*ini_map) + size_vec - 1) {
            T* temp = *ini_map;
            ini_map++;
            ini_vec = *ini_map;
        }
        else {
            ini_vec++;
        }
    }

    T& operator[](int i) {
        i = i + (ini_vec - (*ini_map));
        int i_map = i / size_vec;
        int i_vec = i % size_vec;
        return ini_map[i_map][i_vec];
    }


    void print() {
        std::cout << "[ ";
        for (T** ptr = map; ptr < map + size_map; ptr++) {
            if (ptr < ini_map || ptr > fin_map) {
                std::cout << " - ";
            }
            else {
                std::cout << "{ ";
                for (int i = 0; i < size_vec; i++) {
                    T* current = (*ptr) + i;
                    // Determinar límites válidos en este bloque
                    T* start = (ptr == ini_map) ? ini_vec : *ptr;
                    T* end = (ptr == fin_map) ? fin_vec : (*ptr) + size_vec - 1;
                    if (current < start || current > end) {
                        std::cout << " - ";
                    }
                    else {
                        std::cout << *current << " ";
                    }
                    if (i < size_vec - 1) std::cout << ", ";  // Coma solo si no es el último
                }
                std::cout << "}";
            }
            if (ptr < map + size_map - 1) std::cout << " , ";  // Coma solo si no es el último
        }
        std::cout << " ]" << std::endl;
    }

    /*
    void print() {
        std::cout << "[ ";
        for (T** ptr = map; ptr < map + size_map; ptr++) {
            if (ptr < ini_map || ptr > fin_map) std::cout << " - , ";
            else {
                std::cout << "{ ";
                for (int i = 0; i < size_vec; i++) {
                    std::cout << *((*ptr) + i) << ",";
                }
                std::cout << "}";
            }
        }
        std::cout << "]" << std::endl;
    }
    */
};

int main()
{
    CDeque<int> dq(5, 3);

    dq.push_back(3);
    dq.push_back(7);
    dq.push_front(1);
    dq.push_back(2);
    dq.push_back(4);
    dq.push_back(9);
    dq.push_front(5);

    dq.push_back(12);
    dq.push_back(43);
    dq.push_back(29);

    dq.push_back(52);
    dq.push_back(1);

    dq.print();

    dq.pop_back();
    dq.print();
    dq.pop_back();
    dq.print();

    std::cout << "i[4] = " << dq[4] << "\n";
    std::cout << "modificar i[1] =" << dq[1] << " a 100" << "\n";
    dq[1] = 100;
    dq.print();
    std::cout << "i[1] = " << dq[1] << "\n";
}