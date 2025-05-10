#include <iostream>

template <class T>
struct CNode {
    T val;
    CNode<T>* nodes[2]; // 0 -> left, 1 -> right
    CNode(int v) : val(v) {
        nodes[0] = nullptr;
        nodes[1] = nullptr;
    }
};

template <class T>
struct CBinTree {
    CNode<T>* root = nullptr;

    bool find(int val, CNode<T>**& temp) {
        for (temp = &root; *temp && (*temp)->val != val;) {
            if (val > (*temp)->val) temp = &((*temp)->nodes[1]);
            else temp = &((*temp)->nodes[0]);
        } return *temp != 0;
    }
    bool insert(int val) {
        CNode<T>** p;
        if (!find(val, p)) {
            *p = new CNode<T>(val);
            return true;
        } return false;
    }
    void inorder(CNode<T>* p) {
        if (!p) return;
        inorder(p->nodes[0]);
        std::cout << p->val << "  ";
        inorder(p->nodes[1]);
    }
};


int main()
{
    CBinTree<int> tree;
    tree.insert(5);
    tree.insert(2);
    tree.insert(8);
    tree.insert(9);
    tree.insert(1);
    tree.inorder(tree.root);

}