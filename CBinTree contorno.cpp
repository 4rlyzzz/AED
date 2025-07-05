#include <iostream>
#include <queue>

template<class T>
struct nodo {
    nodo<T>* left;
    nodo<T>* right;
    T val;
    nodo(T val) : val(val), left(nullptr), right(nullptr) {}
};

template<class T>
struct tree {
    nodo<T>* root = nullptr;
    std::vector<int> vec;

    bool find(nodo<T>**& temp, T val) {
        for (temp = &root; *temp && (*temp)->val != val;) {
            if ((*temp)->val < val) temp = &((*temp)->right);
            else temp = &((*temp)->left);
        }
        return *temp != 0;
    }

    void insert(T val) {
        nodo<T>** p;
        if (!find(p, val))
            *p = new nodo<T>(val);
    }

    void in(nodo<T>* n) {
        if (!n) return;
        if (!n->left && !n->right) vec.push_back(n->val);
        in(n->left);
        in(n->right);
    }

    void contorno() {
        if (!root) return;
        vec.push_back(root->val);

        nodo<T>* temp = root->left;
        while (temp) {
            vec.push_back(temp->val);
            if (temp->left) {
                temp = temp->left;
                continue;
            }
            temp = temp->right;
        }
        vec.pop_back();

        nodo<T>* temp2 = root->right;
        while (temp2) {
            vec.push_back(temp2->val);
            if (temp2->right) {
                temp2 = temp2->right;
                continue;
            }
            temp2 = temp2->left;
        }
        vec.pop_back();

        in(root);

        for (int i : vec) {
            std::cout << i << " ";
        }
    }

    void remove(T val) {
        nodo<T>** p;
        if (find(p, val)) {
            if ((*p)->left && (*p)->right) { // caso 2
                nodo<T>** temp = &((*p)->left);
                for (; (*temp)->right; temp = &((*temp)->right));
                p = temp;
            }
            nodo<T>* q = *p;
            if ((*p)->left) {
                *p = (*p)->left;
                delete q;
            }
            else if ((*p)->right) {
                *p = (*p)->right;
                delete q;
            }
            else {
                delete q;
                *p = nullptr;
            }
        }
    }

   

    void preorder(nodo<T>* n) {
        if (!n) return;
        std::cout << n->val << " ";
        preorder(n->left);
        preorder(n->right);
    }
};


int main()
{
    tree<int>t;
    t.insert(20);
    t.insert(10);
    t.insert(30);
    t.insert(15);
    t.insert(5);
    t.insert(25);
    t.insert(35);
    t.insert(8);
    t.insert(6);
    t.insert(32);
    t.insert(33);
    t.insert(21);
    t.insert(27);
    t.insert(13);
    t.insert(17);
    t.insert(18);

    t.preorder(t.root);
    std::cout << "\n\n";
    t.contorno();


    std::cout << "\n\n\n";
    t.remove(1);
    t.preorder(t.root);
}