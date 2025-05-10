#include <iostream>

template <class T>
struct CNode {
    CNode<T>* next;
    CNode<T>* prev;
    int val;

    CNode(int v, CNode<T>* n = nullptr, CNode<T>* p = nullptr) : val(v), next(n), prev(p) {}
};

template <class T>
struct CLEDoublesSorted {
    CNode<T>* head = nullptr;

    bool find(int val, CNode<T>**& temp) {
        for (temp = &head; *temp && (*temp)->val < val; temp = &((*temp)->next));
        return *temp && (*temp)->val == val;
    }
    bool insert(int val) {
        CNode<T>** p;
        if (find(val, p)) return false;

        CNode<T>* dg = new CNode<T>(val);
        dg->next = *p;

        if (head == nullptr) {
            dg->prev = nullptr;
            *p = dg;
        }
        else if (*p == nullptr) {
            CNode<T>* i = head;
            for (; i->next; i = i->next);
            dg->prev = i;
            *p = dg;
        }
        else {
            dg->prev = (*p)->prev;
            (*p)->prev = dg;
            *p = dg;

        }
        return true;
    }
    bool remove(int val) {
        CNode<T>** p;
        if (!find(val, p)) return false;

        CNode<T>* temp = *p;

        if ((*p)->next == nullptr) {
            *p = (*p)->next;
            delete temp;
        }
        else if (*p == head) {
            *p = (*p)->next;
            (*p)->prev = nullptr;
            temp->next = temp->prev = nullptr;
            delete temp;
        }
        else {
            *p = (*p)->next;
            (*p)->prev = temp->prev;
            temp->next = temp->prev = nullptr;
            delete temp;
        }
        return true;
    }
    void print() {
        std::cout << "head->";
        for (CNode<T>* i = head; i; i = i->next) {
            std::cout << i->val << "->";
        }
        std::cout << "null\n";
    }
    void print_prev() {
        std::cout << "prev->";

        CNode<T>* i = head;
        for (; i && i->next; i = i->next);

        for (; i; i = i->prev) {
            std::cout << i->val << "->";
        }
        std::cout << "null\n";
    }
};

int main()
{
    CLEDoublesSorted<int>lesds;
    std::cout << "--------------INSERT--------------\n";

    lesds.insert(1);
    lesds.print();
    lesds.print_prev();
    lesds.insert(4);
    lesds.print();
    lesds.print_prev();
    lesds.insert(3);
    lesds.print();
    lesds.print_prev();

    std::cout << "\n--------------REMOVE--------------\n";

    lesds.remove(3);
    lesds.print();
    lesds.remove(1);
    lesds.print();
    lesds.remove(4);
    lesds.print();
}