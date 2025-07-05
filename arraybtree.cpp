#include <iostream>
#include <vector>
#include <thread>


struct nodo {
    nodo* left;
    nodo* right;
    int valor;
    nodo(int val) : valor(val), left(nullptr), right(nullptr) {}
};


struct btree {
    nodo* root = nullptr;
    
    void build_tree(nodo**n, std::vector<int> data, int i){
		if(!(*n) && i >= data.size() ) return;
		
		(*n) = new nodo(data[i]);
		
		int child_left = (i*2)+1; 
		int child_right = (i*2)+2;
		
		build_tree(&((*n)->left), data, child_left);
		build_tree(&((*n)->right), data, child_right);
	}
	
	void inorder(nodo*n){
		if(!n) return;
		inorder(n->left);
		std::cout << n->valor << " ";
		inorder(n->right);
	}
};


int main() {
	std::vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
	
	btree t;
	
	//t.build_tree( &(t.root), data, 0 );
	t.inorder(t.root);
	
	t.root = new nodo(1);
	std::thread t1(t.build_tree, &(t.root->left), data, 1);
	std::thread t2(t.build_tree, &(t.root->right), data, 2);
	t1.join();
    t2.join();
	
	t.inorder(t.root);
	
}

