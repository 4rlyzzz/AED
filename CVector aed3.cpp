#include <iostream>

template<class T>
struct CVector {
    T* vec;
    int size;
    int count;

    CVector(int size_t) : size(size_t), count(0) {
        vec = new T[size];
    }

    ~CVector() {
        delete vec;
    }

    void expand() {
        int new_size = size * 2;
        T* new_vec = new T[new_size];
        for (int i = 0; i < count; i++)
            *(new_vec + i) = *(vec + i);
        delete vec;
        vec = new_vec;
        size = new_size;
        
    }

    void push_front(T v) {
        if (count == size) expand();
        for (int i = count; i > 0; i--)
            *(vec + i) = *(vec + i - 1);
        *vec = v;
        count++;
    }

    void push_back(T v) {
        if (count == size) expand();
        vec[count] = v;
        count++;
    }

    void pop_front() {
        count--;
        for (int i = 0; i < count; i++) {
            *(vec + i) = *(vec + i + 1);
        }
    }

    void pop_back() {
        if (count == 0) return;
        count--;
    }

    void print() {
        std::cout << "vector: [ ";
        for (T* i = vec; i < vec + count;i++) {
            std::cout << *i << " ";
        }
        std::cout << "]\n";

    }
};

int main()
{
    CVector<int> vec(5);
    vec.push_back(8);
    vec.print();
    vec.pop_back();
    vec.print();
    vec.pop_back();
    vec.print();
    vec.push_back(6);
    vec.push_back(2);
    vec.push_back(7);
    vec.push_back(9);
    vec.print();
}