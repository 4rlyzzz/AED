#include <iostream>

template <class T>
struct CNode {
    CNode<T>* next;
    int val;

    CNode(int v, CNode<T>* n = nullptr) : val(v), next(n) {}
};

template <class T>
struct CLE {
    CNode<T>* head = nullptr;
    CNode<T>* temp = nullptr;

    void push_front(int val) {
        if (!head) {
            head = new CNode<T>(val);
            temp = head;
        }
        else {
            CNode<T>* aux = new CNode<T>(val, head);
            head = aux;
        }
    }
    void push_back(int val) {
        if (!head) {
            head = new CNode<T>(val);
            temp = head;
        }
        else {
            temp->next = new CNode<T>(val);
            temp = temp->next;
        }
    }
    bool pop_back(T& val_return) {
        if (head->next == nullptr) {
            val_return = head->val;
            std::cout << "pop back: " << val_return << std::endl;
            delete head;
            head = nullptr;
            return true;
        }
        else {
            CNode<T>* i = head;
            for (; i->next->next != nullptr; i = i->next);
            val_return = i->next->val;
            std::cout << "pop back: " << val_return << std::endl;
            temp = i;
            delete i->next;
            temp->next = nullptr;
            return true;
        }
        return false;
    }
    bool pop_front(T& val_return) {
        if (head) {
            CNode<T>* aux = head;
            val_return = head->val;
            std::cout << "pop front: " << val_return << std::endl;
            head = head->next;
            delete aux;
            return true;
        }
        return false;
    }
    T& operator[](int index) {

    }
    void print() {
        std::cout << "HEAD->";
        for (CNode<T>* i = head; i != nullptr; i = i->next) {
            std::cout << i->val << "->";
        }
        std::cout << "NULL\n";
    }
};

int main()
{
    CLE<int> le;
    int val;
    le.push_front(5);
    le.print();

    le.pop_front(val);
    le.print();

    le.push_back(1);
    le.print();
    le.push_front(9);

    le.push_back(7);
    le.print();
    le.push_front(3);
    le.print();

    le.pop_back(val);
    le.print();
    le.pop_front(val);
    le.print();
}