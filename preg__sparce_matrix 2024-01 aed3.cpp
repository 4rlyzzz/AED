/*
En la clase SparseMatrix implemente el método set que permita ingresar y actualizar elementos dentro de la Matriz Dispersa, 
la que debe ser implementada en una lista enlazada de elementos Nodo. En método print, imprime los elementos dentro de la lista enlazada 
que representa la matriz dispersa. En Main se proporciona una prueba en donde se llenará los elementos y sus respectivas llamadas a la función 
print para comprobar el correcto funcionamiento de la matriz Dispersa. En la clase SparseMatrix puede adicionar los métodos que considere 
pertinentes, sin embargo no debe modificarse el método print.
*/

#include <iostream>
#include <vector>

using namespace std;

class Nodo
{
public:
    int fil;
    int col;
    int dato;
    Nodo* next;
    Nodo(int v, int f, int c, Nodo*n = nullptr): dato(v), fil(f), col(c), next(n){}
};

class SparseMatrix
{
public:
    vector<Nodo*> vec;

    SparseMatrix() {
        vec.resize(10, nullptr);
    }

    bool find(int v, int x, int y, Nodo**& temp) {
        for (temp = &(vec[x]); *temp && (*temp)->col < y; temp = &((*temp)->next));
        return *temp && (*temp)->col == y;
    }

    void build() {
        Mat = nullptr;
        Nodo* ultimo = nullptr;

        for (int i = 0; i < vec.size(); i++) {
            if (vec[i]) {
                if (!Mat) {
                    Mat = vec[i];
                    ultimo = vec[i];
                }
                else {
                    ultimo->next = vec[i];
                }

                while (ultimo->next && ultimo->next->fil == i) {
                    ultimo = ultimo->next;
                }
            }
        }
        if (ultimo) ultimo->next = nullptr;
    }


    ////////////////////////////


    Nodo* Mat = NULL;
    void set(int fil, int col, int dato);
    void print();
};

void SparseMatrix::set(int fil, int col, int dato)
{
    if (fil >= vec.size() || col >= vec.size()) return;

    Nodo** p;
    Mat = vec[0];

    
    if (find(dato, fil, col, p)) { // existe
        if (dato == 0) { // remove
            Nodo* del = *p;
            *p = (*p)->next;
            delete del;
            return;
        }
        (*p)->dato = dato;
    }
    else { // no existe -> ins
        if (dato == 0) return;
        Nodo* temp = new Nodo(dato, fil, col, *p);

        *p = temp;
    }
    build();
}

void SparseMatrix::print()
{
    cout << "------Mat-----" << endl;
    for (Nodo* p = Mat; p; p = p->next)
        cout << "[" << p->fil << "][" << p->col << "] = " << p->dato << endl;
    cout << "------FIN Mat-----" << endl;
}

int main()
{
    SparseMatrix SM;

    int a[10][10] = { {0,10,20,30,40,50,60,70,80,90},
                      {10,20,30,40,50,60,70,0,80,90},
                      {10,20,30,0,50,60,70,80,90,0},
                      {20,10,90,0,10,20,60,70,80,0},
                      {30,20,90,10,20,30,70,0,80,10},
                      {30,20,0,10,20,30,70,80,90,10},
                      {80,20,20,20,0,60,0,90,90,0},
                      {70,10,30,30,0,70,70,80,80,0},
                      {0,20,30,20,10,70,0,80,80,10},
                      {80,20,90,30,10,0,80,90,90,10},
    };

    int b[10][10] = { {10,0,0,0,0,0,0,0,0,0},
                      {0,20,0,0,0,0,0,0,0,0},
                      {0,0,30,0,0,0,0,0,0,0},
                      {0,0,0,40,0,0,0,0,0,0},
                      {0,0,0,0,50,0,0,0,0,0},
                      {0,0,0,0,0,60,0,0,0,0},
                      {0,0,0,0,0,0,70,0,0,0},
                      {0,0,0,0,0,0,0,80,0,0},
                      {0,0,0,0,0,0,0,0,90,0},
                      {0,0,0,0,0,0,0,0,0,100},
    };

    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            SM.set(i, j, a[i][j]);

    SM.print();

    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            SM.set(i, j, b[i][j]);

    SM.print();
}
