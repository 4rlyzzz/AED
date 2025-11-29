#include <iostream>
#include <list>

template<class T>
struct CFunDispersa {
    int operator () (T v, int s) {
        return v % s;
    }
};

// tipo de dato, contenedor, fun dispe, tamaño
template<class T, class C, class F, int S>
struct CHashTable {
    C* ht;
    F fun_disp;

    CHashTable() {
        ht = new C[S];
    }

    void insert(T v) {
        int i = fun_disp(v, S);
        ht[i].in_ins(v);
    }
    void remove(T v) {
        int i = fun_disp(v, S);
        ht[i].in_rem(v);
    }
    bool find(T v) {
        int i = fun_disp(v, S);
        return ht[i].in_find(v);
    }
    void print() {
        for (int i = 0; i < S; ++i) {
            std::cout << "[ " << i << " ] -> ";
            ht[i].in_print();
        }
    }
};

template< class T>
struct CList {
    std::list<T> list;

    void in_ins(T v) {
        list.push_back(v);
    }
    void in_rem(T v) {
        list.remove(v);
    }
    bool in_find(T v) {
        for (auto i = list.begin(); i != list.end(); i++)
            if (v == *i) return true;
        return false;
    }
    void in_print() {
        for (auto i : list) {
            std::cout << i << " -> ";
        }
        std::cout << "//\n";
    }
};

int main()
{
    CHashTable<int, CList<int>, CFunDispersa<int>, 7> ht;
    ht.insert(7);
    ht.insert(12);
    ht.insert(10);

    ht.print(); std::cout << "\n";

    ht.insert(5);
    ht.print(); std::cout << "\n";

    if (ht.find(5)) std::cout << "SI\n";
    else std::cout << "NO\n";

    if (ht.find(2)) std::cout << "SI\n";
    else std::cout << "NO\n";
    
}