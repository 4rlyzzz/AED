#include <iostream>
#include <vector>
using namespace std;

// Definición del nodo
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// Clase solución
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode* temp1 = list1;
        ListNode* temp2 = list2;
        ListNode* fin = nullptr;
        ListNode* ptr_next = nullptr;

        if (temp1->val >= temp2->val) { 
            fin = ptr_next = temp2; 
            temp2 = temp2->next;
        }
        else { 
            fin = ptr_next = temp1; 
            temp1 = temp1->next;
        }

        while (temp1 != nullptr && temp2 != nullptr) {
            if(temp1->val > temp2->val) {
                //temp2 = temp2->next;
                ptr_next->next = temp2;
                ptr_next = temp2;
                temp2 = temp2->next;
            }
            else {
                ptr_next->next = temp1;
                ptr_next = temp1;
                temp1 = temp1->next;
            }            
        }
        if (temp2 == nullptr) ptr_next->next = temp1;
        else ptr_next->next = temp2;

        return fin;
    }
};

// Función para imprimir una lista enlazada
void printList(ListNode* head) {
    while (head) {
        cout << head->val;
        if (head->next) cout << " -> ";
        head = head->next;
    }
    cout << endl;
}

// Función para crear una lista desde un array
ListNode* createList(const vector<int>& vals) {
    if (vals.empty()) return nullptr;
    ListNode* head = new ListNode(vals[0]);
    ListNode* current = head;
    for (size_t i = 1; i < vals.size(); ++i) {
        current->next = new ListNode(vals[i]);
        current = current->next;
    }
    return head;
}

// Main
int main() {
    vector<int> vals1 = { 2, 5, 9, 11 };
    vector<int> vals2 = { 1, 5, 7 };

    ListNode* list1 = createList(vals1);
    ListNode* list2 = createList(vals2);

    Solution sol;
    ListNode* merged = sol.mergeTwoLists(list1, list2);

    cout << "Merged list: ";
    printList(merged);

    return 0;
}
