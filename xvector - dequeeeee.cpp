#include <iostream>

class XVector
{
public:
    XVector(int size_map, int size_vec);
    ~XVector();

    void expand_map() {
        size_map = size_map * 2;
        int** new_map = new int* [size_map];
        int dif = fin_map - ini_map;
        for (int i = 0; i < (dif + 1); i++) {
            *(new_map+i) = *(map + i);
        }
        ini_map = new_map;
        fin_map = ini_map + dif;
        delete[]map;
        map = new_map;
    }
    void push_back(int v) {
        if (!fin_vec) {
            *map = new int[size_vec];
            ini_map = fin_map = map;
            ini_vec = fin_vec = *map;
            *fin_vec = v;
        }
        else {
            if (fin_map == map + size_map - 1 && fin_vec == *fin_map + size_vec - 1) {
                expand_map(); 
            }
            if (fin_vec == *fin_map + size_vec - 1) { 
                fin_map++;
                *fin_map = new int[size_vec];
                fin_vec = *fin_map;
            }
            else {
                fin_vec++;
            }
            *fin_vec = v;
        }
        size++;
    }
    void push_front(int v) {
        if (!ini_vec) {
            *map = new int[size_vec];
            ini_map = fin_map = map;
            ini_vec = fin_vec = *map + size_vec - 1;
            *ini_vec = v;
        }
        else {
            if (ini_map == map && ini_vec == *ini_map) {
                expand_map();
            }
            if (ini_vec == *ini_map) { 
                ini_map--; 
                *ini_map = new int[size_vec]; 
                ini_vec = *ini_map + size_vec - 1;
            }
            else {
                ini_vec--; 
            }
            *ini_vec = v;
        }
        
        
    size++;
    }
    int& operator[](int i) {
        i = i + (ini_vec - *ini_map);
        int map_i = i / size_vec;
        int vec_i = i % size_vec;
        return ini_map[map_i][vec_i];
    }
    int** map = nullptr;
    int** ini_map = nullptr;
    int** fin_map = nullptr;
    int* vec = nullptr;
    int* ini_vec = nullptr;
    int* fin_vec = nullptr;
    int size_map, size_vec, size;
};

XVector::XVector(int sm, int sv)
{
    size_map = sm;
    size_vec = sv;
    map = new int*[size_map];

}
XVector::~XVector() {
    for (int i = 0; i < size_map; i++) {
        if (map[i] != nullptr) {
            delete[] map[i];
        }
    }
    delete[] map;
}


void print(XVector* p)
{ //no modificar esta función
    for (int i = 0; i < p->size; i++)
        std::cout << (*p)[i] << " ";
    std::cout << "\n";
}

int main()
{
    //no modificar esta función main
    XVector v(4, 3);
    v.push_back(3); v.push_back(8); v.push_back(1);
    v.push_back(4); v.push_back(9); v.push_back(6);
    v.push_back(7);
    print(&v);
    v.push_front(5); v.push_front(2);
    print(&v);
    v.push_front(11); v.push_front(17);
    v.push_back(22);
    print(&v);
    v.push_front(33); v.push_back(77);
    print(&v);
}
