#include <iostream>
#include <vector>
#include <stack>

template<class T>
struct CNodo {
    T valor;
    CNodo<T>* nodos[2];
    T height;

    CNodo(int val) : valor(val), height(1) {
        nodos[1] = nodos[0] = nullptr;
    }
};

template<class T>
struct CAVL {
    CNodo<T>* root = nullptr;

    int height(CNodo<T>* n) {
        if (!n) return 0;
        return n->height;
    }

    int balance_factor(CNodo<T>*n) {
        if (!n) return 0;
        return height(n->nodos[1]) - height(n->nodos[0]); 
    }

    bool sort(T num) {
        return num == 2 || num == -2; // true -> ordenar
    }

    void rr_rotate(CNodo<T>** a_temp) {
        CNodo<T>* b_temp = (*a_temp)->nodos[1];
        CNodo<T>* c_temp = (b_temp)->nodos[1];

        (*a_temp)->height -= 2;

        (*a_temp)->nodos[1] = b_temp->nodos[0];

        b_temp->nodos[0] = *a_temp;
        //b_temp->nodos[1] = c_temp;

        *a_temp = b_temp;
    }

    void rl_rotate(CNodo<T>** a_temp) {
        CNodo<T>* c_temp = (*a_temp)->nodos[1];
        CNodo<T>* b_temp = c_temp->nodos[0];

        (*a_temp)->height -= 2;
        b_temp->height += 1;
        c_temp->height -= 1;

        (*a_temp)->nodos[1] = b_temp->nodos[0];
        c_temp->nodos[0] = b_temp->nodos[1];

        b_temp->nodos[0] = *a_temp;
        b_temp->nodos[1] = c_temp;

        *a_temp = b_temp;
    }

    void ll_rotate(CNodo<T>** c_temp) {
        CNodo<T>* b_temp = (*c_temp)->nodos[0];
        CNodo<T>* a_temp = b_temp->nodos[0];

        (*c_temp)->height -= 2;

        (*c_temp)->nodos[0] = b_temp->nodos[1];

        //b_temp->nodos[0] = a_temp;
        b_temp->nodos[1] = (*c_temp);

        *c_temp = b_temp;
    }

    void lr_rotate(CNodo<T>** c_temp) {
        CNodo<T>* a_temp = (*c_temp)->nodos[0];
        CNodo<T>* b_temp = a_temp->nodos[1];

        (*c_temp)->height -= 2;
        b_temp->height += 1;
        a_temp->height -= 1;

        a_temp->nodos[1] = b_temp->nodos[0];
        (*c_temp)->nodos[0] = b_temp->nodos[1];

        b_temp->nodos[0] = a_temp;
        b_temp->nodos[1] = *c_temp;

        *c_temp = b_temp;
    }


    CNodo<T>* insert(T val, CNodo<T>**n) {
        if (!root) {
            root = new CNodo<T>(val);
            return root;
        }    

        if (!(*n))
            return new CNodo<T>(val);
        else if (val > (*n)->valor)
            (*n)->nodos[1] = insert(val, &((*n)->nodos[1]));
        else if (val < (*n)->valor)
            (*n)->nodos[0] = insert(val, &((*n)->nodos[0]));
        else
            return *n;

        (*n)->height = std::max( height((*n)->nodos[0]), height((*n)->nodos[1])) +1 ;

        int diff_height = balance_factor(*n);

        if ( sort(diff_height) ) { // true -> ordenar
            if (diff_height < 0) { // LL LR
                if ((*n)->nodos[0] && (*n)->nodos[0]->nodos[0]) // LL
                    ll_rotate(n);
                else // LR
                    lr_rotate(n);
            }
            else { // RR RL
                if ((*n)->nodos[1] && (*n)->nodos[1]->nodos[1]) // RR
                    rr_rotate(n);
                else // RL
                    rl_rotate(n);
            }
        }
        return *n;
    }

    bool find(std::stack<CNodo<T>**>& in_vec, CNodo<T>**& pos, int in_val) {
        for (pos = &root; *pos && (*pos)->valor != in_val; ) {

            in_vec.push(pos);
            if ((*pos)->valor < in_val) pos = &((*pos)->nodos[1]);
            else pos = &((*pos)->nodos[0]);
        }
        return *pos != 0;
    }

    void remove(int val) {
        std::stack<CNodo<T>**> path;
        CNodo<T>** p;
        if (find(path, p, val)) {

            if ((*p)->nodos[0] && (*p)->nodos[1]) { // caso 2

                CNodo<T>** temp = &((*p)->nodos[0]); // rep
                if (root->valor == val) // solo para cuando tenga 10 <- 15 -> 40 y quiera borrar el 15
                    path.push(temp);
                for ( ; (*temp)->nodos[1]; ) {
                    path.push(temp);
                    temp = &((*temp)->nodos[1]);
                }
                path.pop();

                (*p)->valor = (*temp)->valor;
                p = temp;
            }

            CNodo<T>* q = *p;
            if ((*p)->nodos[0]) { // caso 1
                *p = (*p)->nodos[0];
                delete q;
            }
            else if ((*p)->nodos[1]) { // caso 1
                *p = (*p)->nodos[1];
                delete q;
            }
            else {
                delete q;
                *p = nullptr;
            }


            // actualizar alturas y balance factor
            while (!path.empty()) {
                CNodo<T>** t = path.top();

                (*t)->height = std::max( height((*t)->nodos[0]), height((*t)->nodos[1]) ) + 1;
                int diff_height = balance_factor(*t);
                if ( sort(diff_height) ) { // 2 o -2 -> true
                    if (diff_height > 0) { // r
                        if ((*t)->nodos[1] && (*t)->nodos[1]->nodos[1]) rr_rotate(t);
                        else rl_rotate(t);
                    }
                    else { // l
                        if ((*t)->nodos[0] && (*t)->nodos[0]->nodos[0]) ll_rotate(t);
                        else lr_rotate(t);
                    }
                }
                path.pop();
            }
        }
    }

    void preorder(CNodo<T>* n) {
        if (!n) return;
        std::cout << n->valor << " ";
        preorder(n->nodos[0]);
        preorder(n->nodos[1]);
    }
};


int main()
{
    CAVL<int> avl;
    avl.insert(40, &avl.root);
    avl.insert(10, &avl.root);
    avl.insert(15, &avl.root);
    avl.insert(14, &avl.root);
    avl.insert(9, &avl.root);

    avl.preorder(avl.root);

    std::cout << "\n\n\n";

    avl.remove(10);
    avl.preorder(avl.root);
}