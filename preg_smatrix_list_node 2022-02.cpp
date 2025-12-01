#include <iostream>
#include <list>
using namespace std;

struct CSNode
{
    CSNode(int _x, int _y, int _v);
    int x, y;
    int value;
};

CSNode::CSNode(int _x, int _y, int _v)
{
    x = _x; y = _y; value = _v;
}



class CSparseMatrix
{
public:

    CSparseMatrix(int xdim = 0, int ydim = 0);
    ~CSparseMatrix();
    bool Set(int x, int y, int value);
    int Get(int x, int y);
    void Print();
    int XDim, YDim;
    list<CSNode> smatrix;

    struct nose {
        int x, y;
        CSparseMatrix* cm;

        void operator=(int v) {
            cm->Set(x,y,v);
        }

        operator int() const {
            return cm->Get(x, y);
        }

    };
    
    nose operator()(int x, int y)
    {
        nose o;
        o.x = x;
        o.y = y;
        o.cm = this;
        return o;
    }
};

CSparseMatrix::CSparseMatrix(int _xdim, int _ydim)
{
    XDim = _xdim; YDim = _ydim;
}

CSparseMatrix::~CSparseMatrix()
{
    smatrix.clear();
}

bool operator==(const CSNode& a, const CSNode& b) {
    return a.x == b.x && a.y == b.y && a.value == b.value;
}

bool CSparseMatrix::Set(int x, int y, int value)
{
    for (auto& i :smatrix) {
        if (i.value != 0 && i.x == x && i.y == y) { // existe -> set / rem
            if (value == 0) { //remove
                smatrix.remove(i);
                return 0;
            }
            else { // set
                i.value = value;
            }
        }
    }
    if (value != 0) {
        smatrix.push_back(CSNode(x, y, value));
    }
    return 0;
}

int CSparseMatrix::Get(int x, int y)
{
    for (auto& i : smatrix) {
        if (i.value != 0) {
            if (i.x == x && i.y == y) {
                return i.value;
            }
        }
    }
    return 0;
}

void CSparseMatrix::Print()
{
    cout << "\n--------------------\n";
    for (int f = 0; f < XDim; f++) {
        for (int c = 0; c < YDim; c++) {
            cout << Get(f, c) << "  ";
        } cout << endl;
    }
    cout << endl;
}

int main(void)
{
    CSparseMatrix m(5, 5);

    m.Set(0, 0, 3);
    m.Print();
    m.Set(2, 1, 5);
    m.Print();
    m.Set(1, 2, 1);
    m.Print();
    m.Set(4, 3, 8);
    m.Print();
    m.Set(0, 4, 6);
    m.Print();
    //----------------------
    m.Set(1, 2, 7);
    m.Print();
    m.Set(4, 3, 0);
    m.Print();
    m.Set(0, 4, 0);
    m.Print();

    std::cout << "\n\n";
    m(0,0) = 0;
    m(4,0) = 1;
    m(4,4) = 2;
    m(0,4) = 3;
    m.Print();
    cout << "\n 0,0 => " << m(0, 0);
    cout << "\n 3,5 => " << m(4, 1);
    cout << "\n 7,3 => " << m(1, 2);


    return 0;
}