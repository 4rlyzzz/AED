#include <iostream>

template <class T>
struct CNode {
    CNode<T>* next;
    T* arr;
    T* top;
    int size = 5;
    CNode(CNode<T>* n = nullptr) : next(n) {
        arr = new T[size];
        top = arr;
    }
};

template <class T>
struct CListArrM {
    CNode<T>* head = nullptr;
    CNode<T>* current = nullptr;

    void push(T val) {
        if (!head) {
            head = new CNode<T>();
            current = head;
        }
        else if (current->top - current->arr == current->size) { // top = arr + 5 -> top - arr = 5
            current->next = new CNode<T>();
            current = current->next;
        }
        *(current->top) = val;
        (current->top)++;
    }
    bool pop(T& val) {
        if (current->arr < current->top) {
            (current->top)--;
            val = *(current->top);
            std::cout << "pop: " << val << std::endl;
            if (current->top - current->arr == 0) {
                CNode<T>* p = head;
                for (; p->next != nullptr && p->next->next != nullptr; p = p->next);
                current = p;
                p->next = nullptr;
                return true;
            }
        }
        return false;
    }
    void print() {
        std::cout << "head->";
        for (CNode<T>* i = head; i; i = i->next) {
            std::cout << "[ ";
            for (T* j = i->arr; j < i->top; j++) {
                std::cout << *j << " ";
            }
            std::cout << "]->";
        }
        std::cout << "null\n";
    }
};
    
int main()
{
    CListArrM<int> lam;
    int val;
    lam.push(5);
    lam.print();

    lam.pop(val);
    lam.print();

    lam.push(3);
    lam.print();
    lam.push(9);
    lam.print();
    lam.push(2);
    lam.print();
    lam.push(1);
    lam.print();
    lam.push(7);
    lam.print();

    lam.pop(val);
    lam.print();

    lam.push(6);
    lam.print();
    lam.push(87);
    lam.print();
    lam.push(12);
    lam.print();
    lam.push(1);
    lam.print();
}