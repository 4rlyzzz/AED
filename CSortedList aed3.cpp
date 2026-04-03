#include <iostream>

template<class T>
struct CNode {
    T val;
    CNode* next;
    CNode(T v, CNode* n = nullptr) :val(v), next(n) {}
};

template<class T>
struct CSortedList {
    CNode<T>* head = nullptr;

    ~CSortedList() {
        while (head) {
            CNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool find(T v, CNode<T>**& p) {
        for (p = &head; *p && (*p)->val < v; p = &((*p)->next));
        return *p && (*p)->val == v;
    }
    bool insert(T v) {
        CNode<T>** q;
        if (find(v, q)) return 0;
        *q = new CNode<T>(v, *q);
        //CNode<T>* temp = new CNode<T>(v, *q);
        //*q = temp;
        //temp->next = *q;
        return 1;
    }
    bool remove(T v) {
        CNode<T>** q;
        if (!find(v, q)) return 0;
        CNode<T>* temp = *q;
        *q = (*q)->next;
        delete temp;
        return 1;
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
    CSortedList<int> t;
    t.insert(11); t.print();
    t.remove(11); t.print();

    t.insert(7); t.print();
    t.insert(19); t.print();
    t.insert(4); t.print();
    t.insert(10); t.print();
    t.insert(11); t.print();

    t.remove(4); t.print();
    t.remove(19); t.print();
    t.remove(11); t.print();
    t.remove(10); t.print();
    t.remove(7); t.print();
    t.remove(7); t.print();
}
