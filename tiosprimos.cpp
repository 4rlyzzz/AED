#include <iostream>
#include <queue>
#include <vector>
#include <utility>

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
    std::vector< std::pair<nodo<T>*, int> > t;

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

    void remove(T val) {
		nodo<T>** p;
		if(find(p, val)) {
			//caso 2
			if((*p)->left && (*p)->right){
				nodo<T>** temp = &((*p)->left);
				for(; (*temp)->left; temp = &((*temp)->left));
				(*p)->val = (*temp)->val;
				p = temp;				
			}
			
			nodo<T>* q = *p;
			
			//caso 1
			if((*p)->left){
				*p = (*p)->left;
				delete q;
			} else if((*p)->right){
				*p = (*p)->right;
				delete q;
			}
			//caso 1
			else{
				delete q;
				*p =  nullptr;
			}
			return;
		}
    }

    void niveles(nodo<T>*root) {
		std::queue< std::pair<nodo<T>*, int> > q;
		
		int nivel = 0;
		int temp = 0;
		q.push({root, nivel});
		t.push_back({root, nivel});
		while(!q.empty()){
			nivel = q.front().second;
			
			if(nivel != temp) std::cout << " | ";
			std::cout << q.front().first->val << " ";
			
			if(q.front().first->left) {
				q.push({q.front().first->left, nivel+1});
				t.push_back({q.front().first->left, nivel+1});

			}
				
			if(q.front().first->right) {
				q.push({q.front().first->right, nivel+1});
				t.push_back({q.front().first->right, nivel+1});
			}

			q.pop();
			temp = nivel;
		}
    }
    
    void nose(T val){
    	int tam = t.size();
    	
    	int i=tam-1;
    	int p=0;
		for(; i>0;i--){
			if(t[i].first->val == val){
				p = (i-1)/2;
				break;
			}
		}
		std::vector<int> tios;
		std::vector<int> primos;
		for(int j=0;j<tam; j++){
			if(t[j].second == t[p].second && j!=p){
				tios.push_back(t[j].first->val);
				if(t[j].first->left)
					primos.push_back(t[j].first->left->val);
				if(t[j].first->right)
					primos.push_back(t[j].first->right->val);
			}
		}
		
		std::cout << "tios " << val << ": ";
	    for(auto x : tios) std::cout << x << " ";
	    std::cout << "\n";
	
	    std::cout << "primos " << val << ": ";
	    for(auto x : primos) std::cout << x << " ";
	    std::cout << "\n";
		}
    
	void find_value(nodo<T>*n, std::pair<int,int>&pair, int value, int parent, int level){
		if(!n) return;
		if(n->val == value){
			pair.first = level;
			pair.second = parent;
			return;
		}
		parent = n->val;
		find_value(n->left, pair, value, parent, level+1);
		find_value(n->right, pair, value, parent, level+1);
	}
	
	void tios_primos(nodo<T>*n, std::vector<int> &tios, std::vector<int> &primos, int level, int parent, int level_p){
		if(!n) return;
		if(level_p == level-2){
			//tios.push_back(n->val);  // abuelo
			if(n->val != parent) {
				tios.push_back(n->val);
				if(n->left)
					primos.push_back(n->left->val); 
				if(n->right) 
					primos.push_back(n->right->val); 
			}
		}
		tios_primos(n->left, tios, primos, level, parent, level_p+1);
		tios_primos(n->right, tios, primos, level, parent, level_p+1);
	}
	
	void print(std::vector<int> &tios, std::vector<int> &primos){
		std::cout << "tios: ";
		for(int i: tios){
			std::cout << i << " ";
		} 
		std::cout << "\nprimos:";
		
		for(int i: primos){
			std::cout << i << " ";
		} 
		std::cout << "\n";
	}

	void nose2(int value){
		std::vector<int>tios;
		std::vector<int>primos;
		
		std::pair<int,int>pair;
		
		find_value(root, pair, value, 0, 0);
		tios_primos(root, tios, primos, pair.first, pair.second, 0);
		std::cout << pair.first << " " << pair.second << "\n"; 
		print(tios, primos);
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

    t.preorder(t.root);
    std::cout << "\n";
    t.niveles(t.root);

    std::cout << "\n\n\n";
    
    t.nose2(15);
    
//    t.remove(10);
//    t.preorder(t.root);
//    std::cout << "\n";
//    t.niveles(t.root);
}
