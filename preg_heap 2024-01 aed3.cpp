/*
Si insertamos esta secuencia en un MaxHeap basado en la topología de un árbol binario (2 hijos), quedaría como en la imagen 1.
Por otro lado, si insertamos esta misma secuencia en un MaxHeap basado en la topología de un árbol ternario (3 hijos), quedaría como en la imagen 2.
En esta pregunta se pide que a partir del siguiente código inicial (preg_heap.cpp), se implemente una clase en C++ para representar un MaxHeap basado en un árbol ternario.
*/

#include <iostream>
#include <vector>
#include <deque>

template <class T>
class CMaxHeap3
{
public:
    void push(int n);
    int top();
    void pop();
    void print();
private:
    std::deque<T> heap;
};

template <class T>
int CMaxHeap3<T>::CMaxHeap3::top()
{
    return 0;
}

template <class T>
void CMaxHeap3<T>::CMaxHeap3::push(int x)
{
    heap.push_back(x);

    int i = heap.size() - 1;


    while (i!=0) {
        int parent = (i - 1) / 3;
        if (heap[i] > heap[parent]) std::swap(heap[i], heap[parent]);
        else break;
        i = parent;
    }
}

template <class T>
void CMaxHeap3<T>::CMaxHeap3::pop()
{
    int j = 0;
    int tam = heap.size();

    std::swap(heap[0], heap[tam-1]);
    heap.pop_back();

    tam = heap.size();

    while (true) {
        int child_left = (j * 3) + 1;
        int child_mid = (j * 3) + 2;
        int child_right = (j * 3) + 3;

        int mayor = j;

        if (child_left < tam && heap[child_left] > heap[mayor]) mayor = child_left;
        if (child_mid < tam && heap[child_mid] > heap[mayor]) mayor = child_mid;
        if (child_right < tam && heap[child_right] > heap[mayor]) mayor = child_right;

        if (mayor == j) break;

        std::swap(heap[j], heap[mayor]);
        j = mayor;
    }
}

template <class T>
void CMaxHeap3<T>::CMaxHeap3::print()
{
    for (auto i = heap.begin(); i != heap.end(); ++i)
        std::cout << *i << " ";
    std::cout << "\n";
}

int main()
{
    CMaxHeap3<int> h;
    std::vector<int> vpush = { 30,35,40,50,43,36,60,51,70,90,66,77,23,21,49,88,73 };
    for (auto i : vpush)
        h.push(i);
    h.print();
    for (int j = 0; j < 5; j++)
        h.pop();
    h.print();
}
