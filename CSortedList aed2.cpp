#include <iostream>

template <class T>
struct CNode {
    CNode<T>* next;
    int val;
    CNode(int v, CNode<T>* n = nullptr) : val(v), next(n) {}
};

template <class T>
struct CLESorted {
    CNode<T>* head = nullptr;

    bool find(int val, CNode<T>**& temp) {
        for (temp = &head; *temp && (*temp)->val < val; temp = &((*temp)->next));
        return *temp && (*temp)->val == val;
    }
    bool insert(int val) {
        CNode<T>** p;
        if (!find(val, p)) {
            CNode<T>* dg = new CNode<T>(val);
            dg->next = *p;
            *p = dg;
            return 1;
        }
        return 0;
    }
    bool remove(int val) {
        CNode<T>** p;
        if (find(val, p)) {
            CNode<T>* dg = *p;
            *p = (*p)->next;
            delete dg;
            return 1;
        }
        return 0;
    }
    void print() {
        std::cout << "HEAD->";
        for (CNode<T>* i = head; i; i = i->next) {
            std::cout << i->val << "->";
        }
        std::cout << "NULL" << std::endl;
    }
};

int main()
{
    CLESorted<int> les;

    std::cout << "--------------INSERT--------------\n";
    les.insert(4);
    les.print();
    les.insert(7);
    les.print();
    les.insert(2);
    les.print();
    les.insert(1);
    les.print();
    les.insert(1);
    les.print();

    std::cout << "\n--------------REMOVE--------------\n";
    les.remove(1);
    les.print();
    les.remove(4);
    les.print();
    les.remove(2);
    les.print();

    les.remove(7);
    les.print();


}