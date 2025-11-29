#include <iostream>
#include <vector>

struct CNode {
    int x, y;
    int val;
    CNode* right;
    CNode* down;
    CNode(int v, int x, int y, CNode* r = nullptr, CNode*d = nullptr) : val(v), x(x), y(y), right(r), down(d){}
};

/*
struct Obj {
    int x, y;
    CMatrizSparza* cms;

    void operator = (int v) {
        cms->set(v, x, y);
    }
};
*/

struct CMatrizSparza {
    //Obj op;
    std::vector<CNode*> x_row;    // -
    std::vector<CNode*> y_colum;  // |

    CMatrizSparza(int size_x, int size_y) {
        x_row.resize(size_x, nullptr);
        y_colum.resize(size_y, nullptr);
    }

    bool find_x(int x, int y, CNode**& temp) {
        for (temp = &(y_colum[y]); *temp && (*temp)->x < x; temp = &((*temp)->right));
        return *temp && (*temp)->x == x;
    }

    bool find_y(int x, int y, CNode**& temp) {
        for (temp = &(x_row[x]); *temp && (*temp)->y < y; temp = &((*temp)->down));
        return *temp && (*temp)->y == y;
    }

    void set(int v, int x, int y) {
        if (x >= x_row.size() || y >= y_colum.size() || x < 0 || y < 0) return;

        CNode** temp_row = nullptr;
        CNode** temp_column = nullptr;

        bool exist_x_row = find_x(x, y, temp_row);
        bool exist_y_col = find_y(x, y, temp_column);

        if (exist_x_row && exist_y_col) { // existe -> set
            if (v == 0) { // remove
                CNode* del = *temp_row;
                *temp_row = (*temp_row)->right;
                *temp_column = (*temp_column)->down;
                delete del;
                return;
            }
            (*temp_row)->val = v;
        }
        else { // no existe -> insert
            if (v == 0) return;
            CNode* neww = new CNode(v, x, y, *temp_column, *temp_row);
            *temp_row = neww;
            *temp_column = neww;
        }
    }

    int get(int x, int y) {
        if (x >= x_row.size() || y >= y_colum.size() || x < 0 || y < 0) return 0;

        CNode** temp_row;
        CNode** temp_column;

        if (find_x(x, y, temp_row) && find_y(x, y, temp_column))
            return (*temp_row)->val;
        return 0;
    }

    void print() {
        for (int i = 0; i < y_colum.size(); i++) { // y
            for (int j = 0; j < x_row.size(); j++) { // x
                std::cout << get(j, i) << " "; // j, i = x, y
            }
            std::cout << "\n";
        }
        std::cout << "\n\n";
    }

    /*
    Obj& operator()(int x, int y) {
        op.x = x;
        op.y = y;
        return op;
    }
    */
};

int main()
{
    CMatrizSparza ms(4, 4);
    ms.set(0, 1, 1);
    ms.print();
    ms.set(7, 1, 1);
    ms.set(10, 2, 1);
    ms.set(16, 3, 1);
    //ms.set(0, 3, 1);

    ms.print();

    std::cout << "(3,1) = " << ms.get(3, 1) << "\n";
    std::cout << "(3,2) = " << ms.get(3, 2) << "\n";
}