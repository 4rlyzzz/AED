#include <iostream>
#include <vector>
#include <queue>

struct nodo {
    int val;
    nodo* left;
    nodo* right;
    nodo(int v) : val(v), left(nullptr), right(nullptr) {}
};
struct btree {
    nodo* root = nullptr;

    void sum(std::vector<int>& vec) {
        int tam = vec.size() * 2 - 1;
        std::vector<int> new_vec(tam);
        
        for (int i = tam / 2, j = 0; i < tam; i++, j++) {
            new_vec[i] = vec[j];
        }
        
        int i = tam - 1;
        while (i >= 1) {
            int parent = (i / 2) - 1;
            new_vec[parent] = new_vec[i] + new_vec[i-1];
            i -= 2;
        }
        insert(new_vec, 0, new_vec.size(), &root);
    }
    
    void insert(const std::vector<int>& vec, int i, int limit, nodo** ptr) {
        if (i >= limit) return;
        *ptr = new nodo(vec[i]);
        insert(vec, (2 * i) + 1, limit, &((*ptr)->left));
        insert(vec, (2 * i) + 2, limit, &((*ptr)->right));
    }
    
    nodo* CreaArbol(int* ini, int* fin) {
        if (ini > fin) return nullptr;

        std::queue<nodo*> cola;

        for (int* p = ini; p <= fin; p++) {
            cola.push(new nodo(*p));
        }

        while (cola.size() > 1) {
            nodo* left = cola.front();
            cola.pop();
            nodo* right = cola.front();
            cola.pop();

            nodo* parent = new nodo(left->val + right->val);
            parent->left = left;
            parent->right = right;

            cola.push(parent);
        }
        return cola.front();
    }

    void print(nodo* n) {
        if (!n) return;
        print(n->left);
        std::cout << n->val << " ";
        print(n->right);
    }
};

int main()
{
    std::vector<int> vec = { 2,4,7,9,10,15,3,25,38,74,1,5,10,13,11,35 };
    std::vector<int> vec2 = { 2,4,7,9,10,15,3,25,38,74,1,5,10,13,11,35 };

    btree tree;
    // forma 1
    tree.root = tree.CreaArbol(&vec[0], &vec[vec.size() - 1]);
    tree.print(tree.root);

    std::cout << "\n\n";

    // forma 2
    tree.sum(vec2);
    tree.print(tree.root);
}