#include <iostream>

struct CNode {
    int val;
    CNode* next;
    CNode(int v, CNode* n = nullptr) : val(v), next(n) {}
};

struct CFowardList {
    CNode* head = nullptr;

    void push_back(int val) {
        CNode* temp = new CNode(val);
        if (head == nullptr) {
            temp->next = head;
            head = temp;
        }
        else {
            CNode* p = head;
            for (; p->next != nullptr; p = p->next);
            p->next = temp;
        }
    }

    void push_back2(int val) {
        CNode* temp = new CNode(val);
        CNode** p = &head;
        for (; *p; p = &((*p)->next));
        *p = temp;
    }

    void push_front(int val) {
        CNode* temp = new CNode(val);
        temp->next = head;
        head = temp;
    }

    void pop_front() {
        if (head == nullptr) return;
        CNode* temp = head;
        head = temp->next;
        delete temp;
    }

    void pop_back() {
        if (head == nullptr) return;
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            return;
        }

        CNode* temp = head;
        for (; temp->next->next != nullptr; temp = temp->next);
        delete temp->next;
        temp->next = nullptr;
    }

    void pop_back2(int val) {
        CNode** p = &head;
        for (; *p && (*p)->next; p = &((*p)->next));
        *p = nullptr;

    }

    void print() {
        std::cout << "HEAD->";
        for (CNode* i = head; i != nullptr; i = i->next) {
            std::cout << i->val << "->";
        }
        std::cout << "NULL\n";
    }
};

int main()
{
    CFowardList f;
    f.push_back(4);
    f.print();
    f.push_back(2);
    f.print();

    f.push_back(7);
    f.print();
    f.pop_front();
    f.print();
    f.pop_front();
    f.print();
    f.pop_front();
    f.print();
}