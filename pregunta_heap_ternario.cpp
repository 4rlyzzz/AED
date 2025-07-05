#include <iostream>
#include <deque>
#include<vector>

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
    if (!heap.empty()) {
        return heap[0];
    }
	return 0;
}

template <class T>
void CMaxHeap3<T>::CMaxHeap3::push(int x)
{
    heap.push_back(x);

    int i = heap.size() - 1;
    
    while (i > 0) {
        int parent = (i - 1) / 3;
        if (heap[i] > heap[parent]) {
            std::swap(heap[i], heap[parent]);
        }
        i = parent;
    }
    
}

template <class T>
void CMaxHeap3<T>::CMaxHeap3::pop()
{
    int j = 0;
    int tam = heap.size();

    std::swap(heap[0], heap[tam - 1]);
    heap.pop_back();
    tam--;
    
    int child_left = 3 * j + 1;
    int child_mid = 3 * j + 2;
    int child_right = 3 * j + 3;
    
    int max_index = 0;
    
    while ( true ) {
        max_index = j;
        if (child_left < tam &&  heap[child_left] > heap[max_index])
            max_index = child_left;
        if (child_mid < tam &&  heap[child_mid] > heap[max_index])
            max_index = child_mid;
        if (child_right < tam &&  heap[child_right] > heap[max_index])
            max_index = child_right;
        
        if (heap[j] < heap[max_index])
            std::swap(heap[j], heap[max_index]);
        else
            break;
        
        j = max_index;
        
        child_left = 3 * j + 1;
        child_mid = 3 * j + 2;
        child_right = 3 * j + 3;
    }
    
}

template <class T>
void CMaxHeap3<T>:: CMaxHeap3::print()
{
    for ( auto i = heap.begin(); i != heap.end(); ++i )
        std::cout<<*i<<" ";
    std::cout<<"\n";
}

int main()
{
    CMaxHeap3<int> h;
    std::vector<int> vpush = {30,35,40,50,43,36,60,51,70,90,66,77,23,21,49,88,73};
    for (auto i : vpush)
        h.push(i);
    h.print();
    for (int j = 0; j < 5; j++)
        h.pop();
    h.print();
}
