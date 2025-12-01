#include <iostream>
#include <vector>
#include <list>
#include <utility>
using namespace std;

class CSMatrix
{
private:
    int dimx, dimy;
    int table_size;

public:
    vector< list< pair<pair<int,int>, int> > > vec;

    CSMatrix(int dx, int dy, int ts)
    {
        dimx = dx;
        dimy = dy;
        table_size = ts;

        vec.resize(table_size);
    }

    ~CSMatrix() {
        for (int i = 0; i < table_size; i++) {
            vec[i].clear();
        }
        vec.clear();
    }

    int disp(int v) {
        return v % table_size;
    }

    int get(int x, int y)
    {
        for (auto i : vec) {
            for (auto j : i) {
                if (j.first.first == x && j.first.second == y) return j.second;
            }
        }
        return 0;
    }

    void set(int x, int y, int v)
    {
        if (x >= dimx || y >= dimy) return;

        int i = disp(x+y);
 
        for (auto& j : vec[i]) {
            if (j.first.first == x && j.first.second == y) { // set
                if (v == 0) { // remove
                    vec[i].remove(j);
                    return;
                }
                j.second = v;
            }
        }
        if (v != 0) // insert
            vec[i].push_back({ {x,y} , v });
    }

    void print()
    {
        for (int i = 0; i < dimx; i++)
        {
            for (int j = 0; j < dimy; j++)
            {
                cout << get(i, j) << "\t";
            }
            cout << endl;
        }
    }
};

int main()
{
    CSMatrix m(5, 5, 7); // Matriz 5x5 con tabla hash de tamaño 7

    cout << "1. Matriz inicial (vacía):" << endl;
    m.print();
    cout << endl;

    cout << "2. Insertando nuevos elementos:" << endl;
    m.set(0, 0, 5);  // Esquina superior izquierda
    m.set(4, 4, 8);  // Esquina inferior derecha
    m.set(2, 2, 3);  // Centro
    m.set(1, 3, 6);  // Posición arbitraria
    m.print();
    cout << endl;

    cout << "3. Modificando elementos existentes:" << endl;
    m.set(0, 0, 9);  // Cambiar 5 por 9
    m.set(2, 2, 7);  // Cambiar 3 por 7
    m.print();
    cout << endl;

    cout << "4. Eliminando elementos (poniendo 0):" << endl;
    m.set(0, 0, 0);  // Eliminar el 9
    m.set(2, 2, 0);  // Eliminar el 7
    m.print();
    cout << endl;

    cout << "5. Intentando eliminar elementos en posiciones vacías:" << endl;
    m.set(3, 3, 0);  // Intentar eliminar en posición vacía
    m.print();
    cout << endl;

    cout << "6. Operaciones mixtas:" << endl;
    m.set(1, 1, 2);  // Insertar nuevo
    m.print(); std::cout << "\n";
    m.set(1, 1, 4);  // Modificar existente
    m.print(); std::cout << "\n";
    m.set(1, 1, 0);  // Eliminar existente
    m.print(); std::cout << "\n";
    m.set(1, 1, 0);  // Intentar eliminar ya eliminado
    m.print(); std::cout << "\n";
    cout << endl;

    return 0;
}
