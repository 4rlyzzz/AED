#include <iostream>
#include <stack>

struct CNode {
    CNode* nodes[2];
    int val;
    int height;
    CNode(int v) : val(v) {
        nodes[0] = nodes[1] = nullptr;
        height = 1;
    }
};

struct CAVL {
    CNode* root = nullptr;
    
    int height(CNode*n) {
        if (!n) return 0;
        return n->height;
    }

    bool sort(int x) {
        if (x == 2 || x == -2) return true;
        else return false;
    }

    int balanceFactor(CNode*n) {
        return height(n->nodes[1]) - height(n->nodes[0]);
    }

    void ll(CNode** a) {
        CNode* b = (*a)->nodes[0];
        CNode* c = b->nodes[0];

        //opt1
        //(*a)->height -= 2;

        (*a)->nodes[0] = b->nodes[1];

        b->nodes[1] = (*a);

        //op2
        (*a)->height = std::max(height((*a)->nodes[0]), height((*a)->nodes[1])) + 1;
        b->height = std::max(height(b->nodes[0]), height(b->nodes[1])) + 1;

        (*a) = b;
    }

    void lr(CNode** a) {
        CNode* b = (*a)->nodes[0];
        CNode* c = b->nodes[1];

        c->height += 1;
        b->height -= 1;
        (*a)->height -= 2;

        b->nodes[1] = c->nodes[0];
        (*a)->nodes[0] = c->nodes[1];

        c->nodes[0] = b;
        c->nodes[1] = (*a);

        (*a) = c;
    }

    void rr(CNode** a) {
        CNode* b = (*a)->nodes[1];
        CNode* c = b->nodes[1];

        (*a)->height -= 2;

        (*a)->nodes[1] = b->nodes[0];

        b->nodes[0] = (*a);

        (*a) = b;
    }

    void rl(CNode** a) {
        CNode* b = (*a)->nodes[0];
        CNode* c = b->nodes[1];

        c->height += 1;
        (*a)->height -= 2;
        b->height -= 1;

        (*a)->nodes[1] = c->nodes[0];
        b->nodes[1] = c->nodes[1];

        c->nodes[0] = (*a);
        c->nodes[1] = b;

        (*a) = c;
    }

    void updateRotations(CNode** n) {
        (*n)->height = std::max(height((*n)->nodes[0]), height((*n)->nodes[1])) + 1;

        int dif_height = balanceFactor(*n);

        if (sort(dif_height)) {
            if (dif_height > 0) { // rr rl
                if ((*n)->nodes[1] && (*n)->nodes[1]->nodes[1]) { // rr
                    rr(n);
                }
                else { // rl
                    rl(n);
                }
            }
            else { // ll lr
                if ((*n)->nodes[0] && (*n)->nodes[0]->nodes[0]) { // ll
                    ll(n);
                }
                else { // lr
                    lr(n);
                }
            }
        }
    }

    CNode* insert(CNode** n, int val) {
        if (!root) {
            root = new CNode(val);
            return root;
        } 
        if (!(*n)) {
            return new CNode(val);
        }
        else if (val > (*n)->val) {
            (*n)->nodes[1] = insert(&((*n)->nodes[1]), val);
        }
        else if (val < (*n)->val) {
            (*n)->nodes[0] = insert(&((*n)->nodes[0]), val);
        }
        else { // =
            return *n;
        }

        updateRotations(n);

        return *n;
    }

    bool find(CNode**& temp, int val, std::stack<CNode**>& st) {
        for (temp = &root; *temp && (*temp)->val != val; ) {
            st.push(temp);
            if (val > (*temp)->val) temp = &((*temp)->nodes[1]);
            else temp = &((*temp)->nodes[0]);
        }
        return *temp != nullptr;
    }

    void remove(int val) {
        std::stack<CNode**> st;
        CNode** p;

        if(!find(p, val, st)) return;

        if ((*p)->nodes[0] && (*p)->nodes[1]) {
            CNode** t = &((*p)->nodes[0]);
            st.push(t);

            while ((*t)->nodes[1]) {
                t = &((*t)->nodes[1]);
                st.push(t);
            }
            st.pop();

            (*p)->val = (*t)->val;
            p = t;
        }
        CNode* del = *p;
        if ((*p)->nodes[0]) {
            *p = (*p)->nodes[0];
        }
        else if ((*p)->nodes[1]) {
            *p = (*p)->nodes[1];
        }
        delete del;
        
        while (!st.empty()) {
            CNode** n = st.top();

            updateRotations(n);

            st.pop();
        }
    }

    void print(CNode* n) {
        if (!n) return;

        print(n->nodes[0]);
        std::cout << n->val << " - h = " << n->height << std::endl;
        print(n->nodes[1]);
    }

};


int main()
{
    CAVL avl;
    avl.insert(&avl.root, 15);
    avl.insert(&avl.root, 7);
    //avl.insert(&avl.root, 7);
    avl.insert(&avl.root, 3);

    avl.print(avl.root);
}