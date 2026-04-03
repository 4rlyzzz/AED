#include <iostream>
#include <queue>
using namespace std;

// Definición de la estructura del nodo del árbol
class Nodo {
public:
    int dato;
    Nodo* left;
    Nodo* right;

    // Constructor del nodo
    Nodo(int valor) {
        dato = valor;
        left = right = nullptr;
    }
};

int height(Nodo* n) {
    if (!n) return 0;
    int l = height(n->left);
    int r = height(n->right);
    return std::max(l, r) + 1;
}

std::queue<Nodo*> q1;
std::queue<Nodo*> q2;

void nt1(Nodo* n, std::queue<Nodo*>& q) {
    q.push(n);
    if (!n) return;
    nt1(n->left, q);
    nt1(n->right, q);
}

void nt2(Nodo* n, std::queue<Nodo*>& q) {
    q.push(n);
    if (!n) return;

    nt2(n->right, q);
    nt2(n->left, q);
}

bool EsSimetrico(Nodo* Raiz)
{
    int l = height(Raiz->left);
    int r = height(Raiz->right);

    if (l == r) {
        nt1(Raiz->left, q1);
        nt2(Raiz->right, q2);
        bool tt = true;
        while (!q1.empty() && !q2.empty()) {

            if ((!q1.front() && !q2.front()) || (q1.front() && q2.front() && q1.front()->dato == q2.front()->dato)) {
                q1.pop();
                q2.pop();
            }
            else {
                tt = false;
                break;
            }
        }
        
        while (!q1.empty()) q1.pop();

        while (!q2.empty()) q2.pop();

        if (tt == false) return false;
        else return true;
    }
    else return false;

};

int main() {
    // Árbol A
    Nodo* RaizA = new Nodo(1);
    // Nivel 2
    RaizA->left = new Nodo(2);
    RaizA->right = new Nodo(2);
    // Nivel 3
    RaizA->left->left = new Nodo(3);
    RaizA->left->right = new Nodo(4);
    RaizA->right->left = new Nodo(4);
    RaizA->right->right = new Nodo(3);
    // Nivel 4
    RaizA->left->left->left = new Nodo(5);
    RaizA->left->left->right = new Nodo(6);
    RaizA->left->right->left = new Nodo(7);
    RaizA->left->right->right = new Nodo(8);
    RaizA->right->left->left = new Nodo(8);
    RaizA->right->left->right = new Nodo(7);
    RaizA->right->right->left = new Nodo(6);
    RaizA->right->right->right = new Nodo(5);

    // Árbol B
    Nodo* RaizB = new Nodo(1);
    // Nivel 2
    RaizB->left = new Nodo(2);
    RaizB->right = new Nodo(2);
    // Nivel 3
    RaizB->left->right = new Nodo(4);
    RaizB->right->right = new Nodo(4);
    // Nivel 4
    RaizB->left->right->right = new Nodo(6);
    RaizB->right->right->left = new Nodo(6);

    // Árbol C
    Nodo* RaizC = new Nodo(10);
    // Nivel 2
    RaizC->left = new Nodo(5);
    RaizC->right = new Nodo(5);
    // Nivel 3
    RaizC->left->left = new Nodo(7);
    RaizC->left->right = new Nodo(8);
    RaizC->right->left = new Nodo(8);
    RaizC->right->right = new Nodo(7);
    // Nivel 4
    RaizC->left->left->left = new Nodo(1);
    RaizC->left->left->right = new Nodo(2);
    RaizC->left->right->left = new Nodo(3);
    RaizC->left->right->right = new Nodo(4);
    RaizC->right->left->left = new Nodo(4);
    RaizC->right->left->right = new Nodo(3);
    RaizC->right->right->left = new Nodo(2);
    RaizC->right->right->right = new Nodo(1);

    // Árbol D
    Nodo* RaizD = new Nodo(10);
    // Nivel 2
    RaizD->left = new Nodo(5);
    RaizD->right = new Nodo(5);
    // Nivel 3
    RaizD->left->left = new Nodo(7);
    RaizD->right->left = new Nodo(7);
    // Nivel 4
    RaizD->left->left->left = new Nodo(1);
    RaizD->left->left->right = new Nodo(2);
    RaizD->right->left->left = new Nodo(1);
    RaizD->right->left->right = new Nodo(3);

    cout << "Arbol A" << (EsSimetrico(RaizA) ? " es " : " no es ") << "simetrico \n";
    cout << "Arbol B" << (EsSimetrico(RaizB) ? " es " : " no es ") << "simetrico \n";
    cout << "Arbol C" << (EsSimetrico(RaizC) ? " es " : " no es ") << "simetrico \n";
    cout << "Arbol D" << (EsSimetrico(RaizD) ? " es " : " no es ") << "simetrico \n";

    return 0;
}