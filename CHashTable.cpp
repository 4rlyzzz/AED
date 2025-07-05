#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>

template <class T>
struct CFd { // funcion de dispersion 
    int operator()(T x) {
        return x; // x % 7
    }
};

// T -> tipo de dato, S -> objeto, F -> fun de dispersion, Sz -> tamaño
template <class T, class S, class Fd, int size> 
struct CHashTable { 
    S* hash; /*  array de entero -> int, array de list->list
                 int *ar = new int[3];  -> [ int | int | int ]
                 CNode *ar = new CNode[3];  -> [ CNode | CNode | CNode ]
                 S *ar = new int[3];  -> [ S | S | S ] -> std::list<int> = S   */ 
    Fd fun_dispersion;

    CHashTable() {
        hash = new S[size];
    }

    ~CHashTable() {
        delete[] hash;
    }
    /*
    bool find(T v) {
        int id = fun_dispersion(v) % size; // v % 7
        hash[id].in_find(v);
        return 0;
    }
    */
    bool insert(T v) {
        int id = fun_dispersion(v) % size; // v % 7
        hash[id].in_insert(v);
        return 0;
    }

    bool remove(T v) {
        int id = fun_dispersion(v) % size; // v % 7
        hash[id].in_remove(v);
        return 0;
    }

    void print() {
        for (int i = 0; i < size; ++i) {
            std::cout << "indice " << i << ": ";
            hash[i].in_print(); 
        }
    }
};

template <class T>
struct adapList {
    std::list<T> list;

    bool in_find(T x) { // funcion propia
        typename std::list<T>::iterator i;
        for (i = list.begin(); i != list.end(); i++) {
            if (x == *i)
                return 1;
        }
        return 0;
    }

    void in_insert(T x) {
        list.push_back(x);
    }

    void in_remove(T x) {
        list.remove(x);
    }

    void in_print() {
        if (list.empty()) {
            std::cout << "// " << std::endl;
            return;
        }

        for (T elem : list) {
            std::cout << elem << " -> ";
        }
        std::cout << "// " << std::endl;
    }
};

template <class T>
struct adapSet {
    std::set<T /*, std::greater<T>*/ > set;

    void in_insert(T x) {
        set.insert(x);
    }

    void in_remove(T x) {
        set.erase(x);
    }

    void in_print() {
        if (set.empty()) {
            std::cout << "// \n";
            return;
        }
        for (int i: set) {
            std::cout << i << "->";
        }
        std::cout << "// " << std::endl;
    }
};

template< class T>
struct adapMap {
    std::map<int, T> map;

    void in_insert(int x, T v) {
        //map[v] = v;
    }

    void in_remove(T v) {
        map.erase(v);
    }

    void in_print() {
        for (const auto& elem : map) {
            std::cout << elem.first << ": " << elem.second << " "; // Imprime la clave y el valor
        }
        std::cout << std::endl;
    }
};

template< class T>
struct adapUnMap {
    //std::unorder_multimap<T> umap;
    void in_insert(T v) {

    }
    void in_remove(T v) {

    }
    void in_print(T v) {

    }
};

template< class T>
struct adapUnSet {
    std::unordered_multiset<T>uset;
    void in_insert(T v) {
        uset.insert(v);
    }

    void in_remove(T v) {
        uset.erase(v);
    }

    void in_print() {
        if (uset.empty()) {
            std::cout << "// \n";
            return;
        }

        for (auto i : uset) {
            std::cout << i << "->";
        }
        std::cout << std::endl;
    }
};

int main() {
    CHashTable<int, adapUnSet<int>, CFd<int>, 7> ht;
    ht.insert(10);
    ht.insert(23);
    ht.insert(34);
    ht.insert(17);
    ht.insert(24);
    ht.insert(45);
    ht.insert(10);

    std::cout << "inserciones:" << std::endl;
    ht.print();


    std::cout << "\n\n\n" << std::endl;

    ht.remove(17);
    std::cout << "remove" << std::endl;
    ht.print();
}