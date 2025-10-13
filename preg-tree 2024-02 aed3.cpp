/*
En la función principal del siguiente programa (preg_tree.cpp), se crea un árbol binario de búsqueda de 4 niveles. 
En la clase CBinTree, hay un método vacío llamado kneighbors(int x, int k). Este método debe encontrar, e imprimir en pantalla, los k vecinos más próximos al valor de x. 
Por ejemplo, considere las siguientes entradas y salidas:
(33,4) => 33 36 41 44
(88,3) => 77 80 88 99
(76,2) => 77 80
En esta pregunta sólo se debe modificar el código del método kneighbors, el resto del programa no se debe modificar.
*/

#include <iostream>
#include <queue>
#include <utility>
#include <vector>
#include <algorithm>   
using namespace std;

////////////////////////////////////////////////////////////////////////////////////////////////////////

struct CBinNode
{
    CBinNode(int _v)
    {
        value = _v; nodes[0] = nodes[1] = 0;
    }
    int value;
    CBinNode* nodes[2];
};

////////////////////////////////////////////////////////////////////////////////////////////////////////

bool comparar123(pair<CBinNode*, int> i, pair<CBinNode*, int>j) {
    return i.second > j.second;
}

class CBinTree
{
public:
    CBinTree();
    ~CBinTree();
    bool Insert(int x);
    void Print();
    void kneighbors(int x, int k);

    
    void niveles(CBinNode* n, int x, std::vector<std::pair<CBinNode*, int>>& v_temp, int k);
    int n_temp = 0;

private:
    bool Find(int x, CBinNode**& p);
    void InOrder(CBinNode* n);
    CBinNode* m_root;
};

CBinTree::CBinTree()
{
    m_root = 0;
}

CBinTree::~CBinTree()
{
}

bool CBinTree::Find(int x, CBinNode**& p)
{
    for (p = &m_root; *p && (*p)->value != x; p = &((*p)->nodes[(*p)->value < x]));
    return *p && (*p)->value == x;
}

bool CBinTree::Insert(int x)
{
    CBinNode** p;
    if (Find(x, p)) return 0;
    *p = new CBinNode(x);
    return 0;
}

void CBinTree::InOrder(CBinNode* n)
{
    if (!n) return;
    InOrder(n->nodes[0]);
    cout << n->value << " ";
    InOrder(n->nodes[1]);
}

void CBinTree::Print()
{
    InOrder(m_root);
    cout << endl;
}

void CBinTree::niveles(CBinNode* n, int x, std::vector<std::pair<CBinNode*, int>>& v_temp, int k) {
    if (!n) return;

    int distancia = std::abs(x - n->value);

    int tam = v_temp.size();
    if (tam < k) {
        v_temp.push_back({ n, distancia});
        tam++;
    }
    else {
        std::sort(v_temp.begin(), v_temp.end(), comparar123);
        if (distancia < v_temp[0].second) {
            v_temp[0] = { n, distancia };
        }
    }

    niveles(n->nodes[0],x, v_temp, k);
    niveles(n->nodes[1],x, v_temp, k);
}

void CBinTree::kneighbors(int x, int k)
{
    std::vector<std::pair<CBinNode*, int>>v_temp;
    niveles(m_root, x, v_temp, k);

    std::cout << "\n(" << x << "," << k << ") => ";

    for (int i = 0; i < k; i++) {
        std:cout << v_temp[i].first->value << " ";
    }
    std::cout << "\n";
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

int main()
{
    CBinTree t;
    t.Insert(55); t.Insert(41); t.Insert(77);
    t.Insert(33); t.Insert(47); t.Insert(61);
    t.Insert(88); t.Insert(20); t.Insert(36);
    t.Insert(44); t.Insert(51); t.Insert(57);
    t.Insert(65); t.Insert(80); t.Insert(99);
    t.Print();

    t.kneighbors(33, 4);
    t.kneighbors(88, 3);
    t.kneighbors(76, 2);
    t.kneighbors(47, 5);
    t.kneighbors(61, 4);
    t.kneighbors(50, 3);
    t.kneighbors(81, 5);
    t.kneighbors(20, 7);
}
