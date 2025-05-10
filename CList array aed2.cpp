#include <iostream>

template <class T>
struct CNode {
    CNode<T>* next;
    int size = 5;
    int cont = 0;
    T* arr;
    CNode(CNode<T>*n = nullptr) : next(n) {
        arr = new T[size];
    }
};

template <class T>
struct CListArr {
    CNode<T>* head = nullptr;
    CNode<T>* top = nullptr;

    void push(T val) {
        if (!head) {
            head = new CNode<T>();
            top = head;
        }
        if (top->cont == top->size) {
            top->next = new CNode<T>();
            top = top->next;
            top->cont = 0;
        }
        *(top->arr + top->cont) = val;
        (top->cont)++;
    }
    bool pop(T& val) {
        if (top->cont > 0) {
            (top->cont)--; // la linea 30 hace que cont sea 5, por eso primero resto para acceder a los indices
            val = *(top->arr + top->cont);
            std::cout << "pop: " << val << std::endl;
            if (top->cont == 0) {
                CNode<T>* p = head;
                for (; p->next != nullptr && p->next->next != nullptr; p = p->next);
                top = p;
                p->next = nullptr;
            }
            return true;
        }
    }
    void print() {
        std::cout << "head->";
        for (CNode<T>* i = head; i; i = i->next) {
            std::cout << "[ ";
            for (int j = 0; j < i->cont; j++) {
                std::cout << *(i->arr + j) << " ";
            }
            std::cout << "]->";
        }
        std::cout << "null\n";
    }
};

int main()
{
    CListArr<int> la;
    int val;
    la.push(5);
    la.print();

    la.pop(val);
    la.print();

    la.push(3);
    la.print();
    la.push(9);
    la.print();
    la.push(2);
    la.print();
    la.push(1);
    la.print();
    la.push(7);
    la.print();

    la.pop(val);
    la.print();

    la.push(6);
    la.print();
    la.push(87);
    la.print();
    la.push(12);
    la.print();
    la.push(1);
    la.print();
    la.pop(val);
    la.print();
    la.pop(val);
    la.print();
    la.pop(val);
    la.print();
}