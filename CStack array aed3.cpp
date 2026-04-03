#include <iostream>

template<class T>
struct pila {
    T ar[10];
    T* top = nullptr;
    bool vacio();
    bool lleno();
    bool push(T a);
    bool pop(T& a);
    void print();
};

template<class T>
bool pila<T>::vacio() { return !top; }

template<class T>
bool pila<T>::lleno() { return top == ar + 9; }

template<class T>
bool pila<T>::push(T a) {
    if (lleno()) return false;
    else {
        if (!top) top = ar;
        else top++;
        *top = a;
        return true;
    }
}

template<class T>
bool pila<T>::pop(T& a) {
    if (vacio()) return false;
    else {
        a = *top;
        top--;
        if (top < ar) top = nullptr;
        return true;
    }
}

template<class T>
void pila<T>::print() {
    for (auto i : ar) {
        std::cout << i << " ";
    }
}
int main()
{
    pila<int> r;
    r.push(44);
    r.push(5);
    r.push(6);
    r.push(8);
    r.print();
}