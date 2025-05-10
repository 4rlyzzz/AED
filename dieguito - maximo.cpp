#include <iostream>
#include <climits> // para INT_MIN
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

    void insert_back(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            return;
        }
        Node* curr = head;
        while (curr->next) {
            curr = curr->next;
        }
        curr->next = newNode;
    }

    void print() {
        Node* curr = head;
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }

    //Funcion para completar
    int find_max()
    {
        int maximum = INT_MIN; //INT_MIN = MINIMO VALOR POSIBLE DE UN ENTERO
        Node* curr = head;
        while (curr)
        {
            // aquí debes actualizar el máximo
            if (curr->data > maximum) {
                maximum = curr->data;
            }
            curr = curr->next;
        }
        return maximum;
    }
};

int main() {
    List myList;

    myList.insert_back(7);
    myList.insert_back(3);
    myList.insert_back(15);
    myList.insert_back(2);
    myList.insert_back(56);
    myList.insert_back(21);
    myList.insert_back(99);

    myList.print();

    cout << "El valor máximo es: " << myList.find_max() << endl;

    return 0;
}
