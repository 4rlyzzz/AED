//Implementa una función que elimine el nodo que está en la posición k desde el final de la lista enlazada simple.
//(Por ejemplo, si la lista es 1 -> 2 -> 3 -> 4 -> 5 y k = 2, debes eliminar el 4.
//Solo se puede modificar remove kth ..., cualquier gestion de punteros se debe hacer en dicha funcion, borrado, etc.

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};


struct List
{
    Node* head;
    List() : head(nullptr) {}

    //INSERTAR NODO AL FINAL
    void insert_back(int val)
    {
        Node* newNode = new Node(val);
        if (!head)
        {
            head = newNode;
            return;
        }

        Node* curr = head;

        while (curr->next)
            curr = curr->next;

        curr->next = newNode;
    }

    // Imprimir la lista
    void print()
    {
        Node* curr = head;
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }

    // Implementar esto
    void remove_kth_from_end(int k)
    {
        int x = 0;
        for (Node* temp = head; temp; temp = temp->next) {
            x++;
        }
        if (k == x) {
            Node* t = head;
            head = head->next;
            delete t;
        }
        else if (k < x) {
            Node* temp2 = head;
            for (int i = 0; i < x - k - 1; i++) {
                temp2 = temp2->next;
            }
            Node* t2 = temp2->next;
            temp2->next = temp2->next->next;
            delete t2;
        }
    }
};

int main() {
    List myList;

    myList.insert_back(1);
    myList.insert_back(2);
    myList.insert_back(3);
    myList.insert_back(4);
    myList.insert_back(5);

    cout << "Lista original: ";
    myList.print();

    int k = 2; // Ejemplo: eliminar el 2do desde el final (4)
    myList.remove_kth_from_end(k);

    cout << "Lista después de eliminar el " << k << "-ésimo nodo desde el final: ";
    myList.print();

    return 0;
}