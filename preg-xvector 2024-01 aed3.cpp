/*
En el siguiente código, link, se presenta una clase llamada XVector. Esta clase es una idea simplificada de un Deque, y debe ser implementado de la siguiente manera.
-	XVector se crea a partir de 2 tamaños, size_map y size_vec, que definen los tamaños del mapa y vectores, respectivamente.
-	Sobre el tamaño del map. Debe duplicarse de tamaño cuando se llene, pero nunca debe reducirse de tamaño.
-	Se deben implementar el constructor XVector y el destructor ˜XVector
-	Se deben implementar los métodos push_back y push_front
-	Se debe implementar el operator []
-	La función Print, que está fuera de la clase XVector, no debe modificarse
-	La función main no debe modificarse
*/

#include <iostream>

class XVector
{
public:
    int cont = 0;
    int cont_map = 0;

    XVector(int size_map, int size_vec);
    ~XVector();
    void resize() {
        int new_tam = size_map * 2;
        int** new_map = new int*[new_tam];

        int j = 0;
        for (int** i = ini_map; i <= fin_map; i++, j++) {
            new_map[j] = *i;
        }

        ini_map = new_map;
        fin_map = ini_map + cont_map - 1;

        delete[] map;
        map = new_map;
        size_map = new_tam;
    }

    int& operator[](int v) {
        int m_map = v / size_vec;
        int m_vec = v % size_vec;
        return map[m_map][m_vec];
    }

    void push_back(int v) {
        if (!fin_map) { // primer vec del map
            *map = new int[size_vec];

            ini_map = fin_map = map;
            ini_vec = fin_vec = *ini_map;

            *ini_vec = v;

            cont_map++;
        }
        else {
            if (fin_vec == *fin_map + size_vec-1) { // vec lleno
                if (fin_map == map + size_map - 1) { // map lleno
                    resize();
                }
                fin_map++;
                *fin_map = new int [size_vec];
                fin_vec = *fin_map;
                *fin_vec = v;

                cont_map++;
            }
            else { // hay espacio
                fin_vec++;
                *fin_vec = v;
            }
        }
        cont++;
    }

    void push_front(int v) {
        if (!ini_map) { // primer vec del map
            *map = new int[size_vec];

            ini_map = fin_map = map;
            ini_vec = fin_vec = *ini_map;

            *ini_vec = v;

            cont_map++;
        }
        else {
            if (fin_vec == ((*fin_map) + size_vec - 1)) { // vec lleno
                if (fin_map == map + size_map - 1) { // map lleno
                    resize();
                }

                fin_map++;
                *fin_map = new int [size_vec];

                int temp_cont = cont;
                while (temp_cont != 0) {
                    int m_map = temp_cont / size_vec;
                    int m_vec = temp_cont % size_vec;

                    int temp = temp_cont - 1;

                    int m_map2 = temp / size_vec;
                    int m_vec2 = temp % size_vec;

                    map[m_map][m_vec] = map[m_map2][m_vec2];

                    temp_cont--;
                }
                
                fin_vec = *fin_map;
                *ini_vec = v;

                cont_map++;
            }
            else { // hay espacio



                int temp_cont = cont;
                while (temp_cont != 0) {
                    int m_map = temp_cont / size_vec;
                    int m_vec = temp_cont % size_vec;

                    int temp = temp_cont - 1;

                    int m_map2 = temp / size_vec;
                    int m_vec2 = temp % size_vec;

                    map[m_map][m_vec] = map[m_map2][m_vec2];

                    temp_cont--;
                }
                *ini_vec = v;
                fin_vec++;
            }
        }
        cont++;
    }

    int** map;

    int** ini_map = nullptr;
    int** fin_map = nullptr;

    int* ini_vec = nullptr;
    int* fin_vec = nullptr;

    

    int size_map, size_vec;
};

XVector::XVector(int sm, int sv)
{
    size_map = sm;
    size_vec = sv;
    map = new int*[size_map];
}

XVector::~XVector()
{
}

void print(XVector* p)
{ //no modificar esta función
    for (int i = 0; i < p->cont; i++)
        std::cout << (*p)[i] << " ";
    std::cout << "\n";
}

int main()
{
    //no modificar esta función main
    XVector v(4, 3);
    v.push_back(3); v.push_back(8); v.push_back(1);
    v.push_back(4); v.push_back(9); v.push_back(6);
    v.push_back(7);
    print(&v);
    v.push_front(5); v.push_front(2);
    print(&v);
    v.push_front(11); v.push_front(17);
    v.push_back(22);
    print(&v);
    v.push_front(33); v.push_back(77);
    print(&v);
}
