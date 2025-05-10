#include <iostream>

template <class T>
struct CNode {
    CNode<T>* next;
    CNode<T>* prev;
    int val;
    CNode(int v, CNode<T>* n = nullptr, CNode<T>* p = nullptr) : val(v), next(n), prev(p) {}
};

template <class T>
struct CLEDouble {
    CNode<T>* head = nullptr;
    CNode<T>* bottom = nullptr;

    void push_back(int val) {
        if (!head) {
            head = new CNode<T>(val);
            bottom = head;
        }
        else {
            CNode<T>* dg = new CNode<T>(val, nullptr, bottom);
            bottom->next = dg;
            bottom = bottom->next;
        }
    }
    void push_front(int val) {
        if (!head) {
            head = new CNode<T>(val);
            bottom = head;
        }
        else {
            CNode<T>*dg = new CNode<T>(val,head, nullptr);
            head->prev = dg;
            head = dg;
        }
    }
    bool pop_back(int& val) {
        if (head->next == nullptr) {
            val = head->val;
            std::cout << "pop back: " << val << std::endl;
            delete head;
            head = nullptr;
            return true;
        }
        else {
            CNode<T>* dg = head;
            for (; dg->next->next != nullptr; dg = dg->next);
            val = bottom->val;
            std::cout << "pop back: " << val << std::endl;
            dg->next = nullptr;
            bottom = dg;
            delete dg->next;
            return true;
        }
    }
    bool pop_front(int& val) {
        if (head) {
            val = head->val;
            std::cout << "pop front: " << val << std::endl;
            CNode<T>* dg = head;
            head = head->next;
            //head->prev = dg->next = nullptr; // no funciona si hay un nodo porque head no tendria prev
            delete dg;
            return true;
        }
        return false;
    }
    void print() {
        std::cout << "HEAD->";
        for (CNode<T>* i = head; i; i = i->next) {
            std::cout << i->val << "->";
        }
        std::cout << "NULL\n";
    }
    void print_reverse() {
        CNode<T>* i = head;
        for (; i->next; i = i->next);

        std::cout << "reverse: NULL->";
        for (; i; i = i->prev) {
            std::cout << i->val << "->";
        }
        std::cout << "HEAD\n";
    }
};

int main()
{
    CLEDouble<int>lesd;
    int val;
    lesd.push_front(5);
    lesd.print();

    lesd.pop_front(val);
    lesd.print();

    lesd.push_front(7);
    lesd.print();
    lesd.print_reverse();
    

    lesd.push_back(99);
    lesd.print();
    lesd.print_reverse();


    lesd.push_front(1);
    lesd.print();
    //lesd.print_reverse();

    lesd.push_back(44);
    lesd.print();
    //lesd.print_reverse();
    lesd.push_back(22);
    lesd.print();
    //lesd.print_reverse();

    lesd.pop_back(val);
    lesd.print();

    lesd.pop_front(val);
    lesd.print();
}