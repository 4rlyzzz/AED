#include <iostream>

template<class T>
struct CNode {
    CNode<T>* next;
    CNode<T>* prev;
    T val;
    CNode(T v, CNode<T>* n = nullptr, CNode<T>* p = nullptr) : val(v), next(n), prev(p) {}
};

template<class T>
struct CListCircular {
    CNode<T>* head = nullptr;
    bool into = true;

    bool find(CNode<T>**& q, T v) {
        for (q = &head; (*q)->val < v && (*q)->next != head; q = &((*q)->next));
        if ((*q)->next == head && into == true) 
            q = &((*q)->next);
        return *q && (*q)->val == v;
    }
                                                   
    void insert(T v) {
        into = true;
        CNode<T>** p;

        if (head == nullptr) {
            head = new CNode<T>(v);
            head->next = head->prev = head;
            return;
        }

        if (find(p, v)) return;

        CNode<T>*temp = new CNode<T>(v);
        temp->next = *p;

        if ((*p) == head) {
            (*p)->prev = temp;
            CNode<T>** i = &head;
            for (; *i && (*i)->next != head; i = &((*i)->next));
            (*i)->next = temp;
            temp->prev = *i;

            if ((*p)->val > v)  // se agrega desde el head
                head = temp;
        }
        else {
            CNode<T>** i;
            for (i = &head; *i && (*i)->next != *p; i = &((*i)->next));
            (*p)->prev = temp;
            (*i)->next = temp;
            temp->prev = *i;
        }
        
    }

    void remove(T v) {
        into = false;
        CNode<T>** p;
        if (head == nullptr || !find(p, v)) return;

        CNode<T>* temp = *p;

        if (*p == head) { // primer elemento
            if ((*p)->next == head && (*p)->prev == head) {
                delete temp;
                head = nullptr;
                return;
            }
            CNode<T>** i = &head;
            for (; *i && (*i)->next != head; i = &((*i)->next));
            (*i)->next = (*p)->next;
            (*p)->prev = *i;
            head = (*p)->next;
            delete temp;
        }

        else if ((*p)->next == head) { // ultimo elemento
            CNode<T>** i;
            for (i = &head; *i && (*i)->next != *p; i = &((*i)->next));
            (*i)->next = head;
            head->prev = *i;
            delete temp;
        }
        else {
            CNode<T>** i;
            for (i = &head; *i && (*i)->next != *p; i = &((*i)->next));
            (*i)->next = (*p)->next;
            p = &((*p)->next);
            (*p)->prev = *i;
            delete temp;
        }
    }

    void print() {
        std::cout << "HEAD->";
        CNode<T>* i = head;
        for (; i && i->next != head; i = i->next) {
            std::cout << i->val << "->";
        }
        if (head != nullptr) std::cout << i->val << "->";
        std::cout << "HEAD\n";
    }


    /*
        int cont = 0;
        CNode<T>* ptr = head;
        std::cout << "head->";
        while (head && cont < 1)
        {
            std::cout << ptr->val << " -> ";
            ptr = ptr->next;
            if (ptr == head) cont++;
        }
        std::cout << std::endl;
        if (head) std::cout << ptr->val;
        std::cout << " <- head \n "; 

    */
};  

int main() {
    CListCircular<int> c;
    c.insert(5);
    c.insert(7);
    c.insert(10);
    c.insert(4);
    c.insert(11);
    //c.insert(13);
    c.print();

    c.remove(4);
    c.print();
    c.remove(11);
    c.print();
    c.remove(7);
    c.print();
    c.remove(10);
    c.print();
    c.remove(5);
    c.print();
}