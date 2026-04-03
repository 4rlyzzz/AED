#include <iostream>
#include<queue>
#include<utility>

template<class T>
struct CNode {
    T val;
    CNode<T>* nodes[2]; // 0=left , 1=right
    CNode(T v) : val(v) {
        nodes[0] = nodes[1] = nullptr;
    }
};

template<class T>
struct CBinTree {
    CNode<T>* root = nullptr;
    bool brep = false;
    
    void destroy(CNode<T>* root) {
        if (!root) return;
        destroy(root->nodes[0]);
        destroy(root->nodes[1]);
        delete root;
    }

    ~CBinTree() {
        destroy(root);
    }

    bool find(T v, CNode<T>**& p) {
        for (p = &root; *p && (*p)->val != v; ) { // 
            if (v > (*p)->val) p = &((*p)->nodes[1]);
            else p = &((*p)->nodes[0]);
        }
        return *p != nullptr;
    }

    bool insert(T v) {
        CNode<T>** q;
        if (find(v, q)) return false;
        *q = new CNode<T>(v);
        return true;
    }

    CNode<T>** rep(CNode<T>**& q) {

        for (q = &((*q)->nodes[!brep]); (*q)->nodes[brep]; q = &((*q)->nodes[brep]));        
        brep = !brep;
        return q;
    }

    bool remove(T v) {
        CNode<T>** q;
        if (!find(v, q)) return false;
        
        if ((*q)->nodes[0] && (*q)->nodes[1]) { //caso2 optimizado
            CNode<T>** temp = rep(q);
            (*temp)->val = (*q)->val;
            delete temp;
        }
        /*
        if ((*q)->nodes[0] && (*q)->nodes[1]) { //caso2
            CNode<T>** temp = &((*q)->nodes[0]);
            for (; (*temp)->nodes[1]; temp = &((*temp)->nodes[1]));
            (*temp)->val = (*q)->val;
            delete temp;
        }
        */
        CNode<T>* temp = *q;
        if ((*q)->nodes[0]) { //caso1
            *q = (*q)->nodes[0];
            delete temp;
        }
        else if ((*q)->nodes[1]) { // si lo pones como else y evaluas el caso 0 aca, funciona 
            *q = (*q)->nodes[1];
            delete temp;
        }
        else { //caso0
            delete temp;
            *q = nullptr;
        }
        return true;
    }

    void inorder(CNode<T>* root) {
        if (root == nullptr) return;
        inorder(root->nodes[0]);
        std::cout << root->val << " ";
        inorder(root->nodes[1]);
    }

    void preorder(CNode<T>* root) {
        if (root == nullptr) return;
        std::cout << root->val << " ";
        preorder(root->nodes[0]);
        preorder(root->nodes[1]);
    }

    void postorder(CNode<T>* root) {
        if (root == nullptr) return;
        postorder(root->nodes[1]);
        postorder(root->nodes[0]);
        std::cout << root->val << " ";
    }

    void level_queue(CNode<T>* root) {
        std::queue<std::pair<CNode<T>*, int>> q;
        int nivel = 0;
        int prev = 0;
        q.push({ root,nivel });

        while (!q.empty()) {
            nivel = q.front().second;

            if (prev != nivel) std::cout << "  |  ";
            std::cout << q.front().first->val << "  n= " << nivel << " ";

            if (q.front().first->nodes[0])
                q.push({q.front().first->nodes[0], nivel + 1});
            if(q.front().first->nodes[1])
                q.push({ q.front().first->nodes[1], nivel + 1 });
            prev = nivel;
            q.pop();
        }
    }

    void level_queue2(CNode<T>* root) {
        std::queue<CNode<T>*> q;
        q.push(root);
        while (!q.empty()) {
            std::cout << q.front()->val << " ";
            if (q.front()->nodes[0])
                q.push(q.front()->nodes[0]);
            if(q.front()->nodes[1])
                q.push(q.front()->nodes[1]);
            q.pop();
        }
    }

    void profundidad_stack() {

    }
    /*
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
    */

    int height(CNode<T>* root) {
        if (!root) return 0;
        
        int l = height(root->nodes[0]);
        int r = height(root->nodes[1]);

        return 1 + std::max(l, r);
    }
};


int main()
{
    CBinTree<int> t;
    t.insert(60);
    t.insert(50);
    t.insert(70);
    t.insert(47);
    t.insert(55);
    t.insert(65);
    t.insert(75);
    t.insert(67);
    t.inorder(t.root);

    std::cout << "\naltura = " << t.height(t.root) << "\n";

    //t.remove(65);
    //t.inorder(t.root);
    std::cout << "\n";

    t.level_queue(t.root);
    std::cout << "\n";
    t.level_queue2(t.root);

}
