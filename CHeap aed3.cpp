#include <iostream>
#include <vector>

bool comp1(int i, int j) {
    return i > j;
}

bool comp2(int i, int j) {
    return i < j;
}

struct CHeap {
    std::vector<int> heap;

    void push(int val) {
        heap.push_back(val);
        
        int i = heap.size() - 1;

        while (i > 0) {
            int parent = (i - 1) / 2;
            if (comp1(heap[i], heap[parent])) {
                std::swap(heap[i], heap[parent]);
            }
            i = parent;
        }
    }
    void pop() {
        std::swap(heap[0], heap[heap.size() - 1]);
        heap.pop_back();

        int size = heap.size();
        int j = 0;

        while (j < size && ((j * 2 + 2) < size && (j * 2 + 1) < size)) {
            int child_left = (j * 2) + 1;
            int child_right = (j * 2) + 2;

            if (comp1(heap[child_left], heap[child_right])) {
                std::swap(heap[j], heap[child_left]);
                j = child_left;
            }
            else {
                std::swap(heap[j], heap[child_right]);
                j = child_right;
            }
        }
    }

    void print() {
        for (auto i : heap) {
            std::cout << i << " ";
        }
        std::cout << std::endl;
    }
};

int main()
{
    CHeap h;

    std::cout << "--------------------PUSH--------------------\n";
    h.push(80);
    h.print();
    h.push(72);
    h.print();
    h.push(30);
    h.print();
    h.push(75);
    h.print();

    h.push(85);
    h.print();

    h.push(55);
    h.print();
    h.push(10);
    h.print();
    h.push(99);
    h.print();
    h.push(47);
    h.print();
    h.push(120);
    
    h.print();

    std::cout << "\n--------------------POP---------------------\n";
    h.pop();
    h.print();
}
