#include <iostream>
#include <queue>
#include <stack>
#include <utility>


template <class T>
struct node {
    node<T>* nodes[2];
    T val;
    node(T v) : val(v) {
        nodes[0] = nodes[1] = nullptr;
    }
};

template <class T>
struct btree {
    node<T>* root = nullptr;

    bool find(T val, node<T>**& temp) {
        for (temp = &root; *temp && (*temp)->val != val; ) {
            if (val > (*temp)->val) temp = &((*temp)->nodes[1]);
            else temp = &((*temp)->nodes[0]);
        }
        return *temp != 0;
    }

    bool insert(T val) {
        node<T>** p;
        if (!find(val, p)) {
            *p = new node<T>(val);
            return true;
        } return false;
    }

    node<T>** rep(node<T>**& p) {
        node<T>** temp = &((*p)->nodes[0]);
        for (; (*temp)->nodes[1]; temp = &((*temp)->nodes[1]));
        return temp;
    }
    bool remove(T val) {
        node<T>** p;
        if (find(val, p)) {

            if ((*p)->nodes[0] && (*p)->nodes[1]) { // caso 2
                node<T>** q = rep(p);
                (*p)->val = (*q)->val;
                p = q;
            }

            node<T>* temp = *p;
            if ((*p)->nodes[0]) { // caso 1
                *p = (*p)->nodes[0];
                delete temp;
            }
            else if ((*p)->nodes[1]) { // caso 1
                *p = (*p)->nodes[1];
                delete temp;
            }
            else { // caso 0
                delete temp;
                *p = nullptr;
            }
            return true;
        }
        return false;
    }

    void inorder(node<T>* root) {
        if (!root) return;
        inorder(root->nodes[0]);
        std::cout << root->val << " ";
        inorder(root->nodes[1]);
    }

    void preorder(node<T>* root) {
        if (!root) return;
        std::cout << root->val << " ";
        preorder(root->nodes[0]);
        preorder(root->nodes[1]);
    }

    void postorder(node<T>* root) {
        if (!root) return;
        postorder(root->nodes[0]);
        postorder(root->nodes[1]);
        std::cout << root->val << " ";
    }

    void reverse(node<T>*root) {
        if (!root) return;
        reverse(root->nodes[1]);
        std::cout << root->val << " ";
        reverse(root->nodes[0]);
    }

    void niveles_queue_pair(node<T>* root) {
        std::queue< std::pair<node<T>*, int> > q;
        int nivel = 0;
        int previo = 0;
        q.push({ root, nivel });
        while (!q.empty()) {
            nivel = q.front().second;
            if (nivel != previo) std::cout << " - ";
            std::cout << q.front().first->val << " ";

            if (q.front().first->nodes[0]) 
                q.push({ q.front().first->nodes[0], nivel + 1 });
            if (q.front().first->nodes[1]) 
                q.push({ q.front().first->nodes[1], nivel + 1 });
            previo = nivel;
            q.pop();
        }
    }

    void niveles_queue_struct(node<T>* root) {
        struct datos {
            int valor;
            node<T>* nodo = nullptr;
            datos(node<T>*n, int v) : nodo(n), valor(v) {}
        };
        int nivel = 0;
        int previo = 0;
        std::queue<datos> q;

        q.push(datos(root, nivel));
        while (!q.empty()) {
            nivel = q.front().valor;
            if (nivel != previo) std::cout << " - ";
            std::cout << q.front().nodo->val << " "; // todo lo que sea de nodo->***** son de la clase node (l7)

            if (q.front().nodo->nodes[0])
                q.push(datos(q.front().nodo->nodes[0], nivel + 1));

            if (q.front().nodo->nodes[1])
                q.push(datos(q.front().nodo->nodes[1], nivel + 1));
            previo = nivel;
            q.pop();
        }
    }

    void profundidad_stack_pair(node<T>* root) {
        std::stack<std::pair<node<T>*, int>> s;
        int estado = 0;
        s.push({ root, estado });

        while (!s.empty()) {
            if (s.top().second == 0) std::cout << s.top().first->val << " "; // preorder

            if (s.top().first->nodes[0] && s.top().second == 0) {
                s.top().second = 1;
                s.push({ s.top().first->nodes[0], estado });
                continue;
            }
            //if (s.top().second == 0 || s.top().second == 1) std::cout << s.top().first->val << " "; // inorder
            if (s.top().first->nodes[1] && s.top().second != 2) {
                s.top().second = 2;
                s.push({ s.top().first->nodes[1], estado });
                continue;
            }
            s.pop();
        }
    }

    void profundidad_stack_struct(node<T>* root) {
        struct datos {
            int valor;
            node<T>* nodo = nullptr;
            datos (int v, node<T>*n) : valor(v), nodo(n) {}
        };
        int estado = 0;
        std::stack<datos> s;
        s.push(datos(estado, root));
        while (!s.empty()) {
            if (s.top().valor == 0) std::cout << s.top().nodo->val << " ";
            if (s.top().nodo->nodes[0] && s.top().valor == 0) {
                s.top().valor = 1;
                s.push(datos(estado, s.top().nodo->nodes[0]));
                continue;
            }
            if (s.top().nodo->nodes[1] && s.top().valor != 2) {
                s.top().valor = 2;
                s.push(datos(estado, s.top().nodo->nodes[1]));
                continue;
            }
            s.pop();
        }
    }
};

int main()
{
    btree<int> t;
    t.insert(12);
    t.insert(8);
    t.insert(6);
    t.insert(20);
    t.insert(13);
    t.insert(17);
    t.insert(7);
    t.insert(15);


    std::cout << "-------------Recorridos Iterativos-------------\n";

    std::cout << "inorder: \t";
    t.inorder(t.root);
    std::cout << "\npreorder: \t";
    t.preorder(t.root);
    std::cout << "\npostorder: \t";
    t.postorder(t.root);
    std::cout << "\nreverse: \t";
    t.reverse(t.root);

    std::cout << "\n\n-------------Recorridos Recursivos-------------";

    std::cout << "\nniveles normal: ";
    t.niveles_queue_pair(t.root);
    std::cout << "\nniveles struct: ";
    t.niveles_queue_struct(t.root);
    std::cout << "\nprof normal: \t";
    t.profundidad_stack_pair(t.root);
    std::cout << "\nprof struct: \t";
    t.profundidad_stack_struct(t.root);


    ///////////////////////////////////////////////////


    std::cout << "\n\n\n\n-------------Recorridos Iterativos-------------";

    t.remove(8);

    std::cout << "\ninorder: \t";
    t.inorder(t.root);
    std::cout << "\npreorder: \t";
    t.preorder(t.root);
    std::cout << "\npostorder: \t";
    t.postorder(t.root);
    std::cout << "\nreverse: \t";
    t.reverse(t.root);

    std::cout << "\n\n-------------Recorridos Recursivos-------------";

    std::cout << "\nniveles normal: ";
    t.niveles_queue_pair(t.root);
    std::cout << "\nniveles struct: ";
    t.niveles_queue_struct(t.root);
    std::cout << "\nprof normal: \t";
    t.profundidad_stack_pair(t.root);
    std::cout << "\nprof struct: \t";
    t.profundidad_stack_struct(t.root);
}