#include <iostream>
#include <vector>

template<class T> 
struct CNodo {
    int x, y, val;
    CNodo<T>* right;
    CNodo<T>* down;
    CNodo(int v, int x, int y, CNodo<T>* right = nullptr, CNodo<T>* down = nullptr) : val(v), x(x), y(y), right(right), down(down) {}

};

template<class T> 
struct Cholo;

template<class T> 
struct CMatriz {
    std::vector< CNodo<T>* > column;
    std::vector< CNodo<T>* > row;
    Cholo<T> diego;

    CMatriz(int f, int c) {
        row.resize(f, nullptr);
        column.resize(c, nullptr);
        diego.matriz = this;
    }

    bool find_column(CNodo<T>**& p, T x, T y) {
        for (p = &(column[y]); *p && (*p)->x <= x; p = &((*p)->down)) {
            if ((*p)->x == x) return true;
        }
        return false;
    }

    bool find_row(CNodo<T>**& p, T x, T y) {
        for (p = &(row[x]); *p && (*p)->y <= y; p = &((*p)->right)) {
            if ((*p)->y == y) return true;
        }
        return false;
    }

    void set(T val, T x, T y) {
        if (x >= row.size() || y >= column.size()) return;

        CNodo<T>** temp_row = nullptr;
        CNodo<T>** temp_column = nullptr;

        bool columna = find_column(temp_column, x, y);
        bool fila = find_row(temp_row, x, y);

        if (columna && fila) {
            if (val == 0) {
                CNodo<T>* del = *temp_column;
                *temp_column = (*temp_column)->down;
                *temp_row = (*temp_row)->right; ///////

                delete del;
                return;
            }
            (*temp_column)->val = val;
        }
        else {
            CNodo<T>* q = new CNodo<T>(val, x, y);
            q->down = *temp_column;
            q->right = *temp_row;

            *temp_column = q;
            *temp_row = q;
        }
    }

    T get(T x, T y) {
        if (x >= row.size() || y >= column.size()) return 0;

        CNodo<T>** temp_row = nullptr;
        CNodo<T>** temp_column = nullptr;

        if (find_column(temp_column, x, y) && find_row(temp_row, x, y)) {
            return (*temp_column)->val;
        }
        return 0;
    }

    void print() {
        for (int i = 0; i < column.size(); i++) {
            for (int j = 0; j < row.size(); j++) {
                std::cout << get(j, i) << " ";
            }
            std::cout << "\n";
        }
    }

    Cholo<T>& operator()(T x, T y) {
        diego.x = x;
        diego.y = y;
        return diego;
    }
    
};

template<class T>
struct Cholo {
    T x, y;
    CMatriz<T>* matriz;
    
    void operator = (T val) {
        matriz->set(val, x, y);
    }
};



int main()
{
    CMatriz<int> m(6, 6);
    m.set(7, 3, 4);
    m.set(9, 1, 3);
    m.get(1, 0);
    m.print();

    std::cout << "\n";

    m(3, 1)  = 1;
    m.print();
}