#include <iostream>
using namespace std;

// Definición de la estructura del nodo del árbol
class Nodo {
public:
    int dato;
    Nodo* left;
    Nodo* right;

    // Constructor del nodo
    Nodo(int valor) {
        dato = valor;
        left = right = nullptr;
    }
};

void nose4(Nodo *Raiz1, Nodo *Raiz2, bool &es_o_no_es){
	if(Raiz1 && Raiz2 && Raiz1->dato != Raiz2->dato ) {
		es_o_no_es = false;
		return;
	}
	if(Raiz1 && !Raiz2 || !Raiz1 && Raiz2){
		es_o_no_es = false;
		return;
	}	
	if(!Raiz1 && !Raiz2) return;
	
	nose4(Raiz1->left, Raiz2->right, es_o_no_es);
	nose4(Raiz1->right, Raiz2->left, es_o_no_es);
}

bool EsSimetrico(Nodo *Raiz)
{
	if(!Raiz) return true;
	bool es_o_no_es = true;
	nose4(Raiz->left, Raiz->right, es_o_no_es);
  	return es_o_no_es;
};

int main() {
	
	// Caso 1: Árbol vacío (simétrico)
    Nodo* raiz1 = nullptr;
    cout << "Caso 1: Árbol vacío: " << (EsSimetrico(raiz1) ? "Es simétrico" : "No es simétrico") << endl;

    // Caso 2: Árbol con un solo nodo (simétrico)
    Nodo* raiz2 = new Nodo(1);
    cout << "Caso 2: Árbol con un solo nodo: " << (EsSimetrico(raiz2) ? "Es simétrico" : "No es simétrico") << endl;

    // Caso 3: Árbol simétrico
    Nodo* raiz3 = new Nodo(1);
    raiz3->left = new Nodo(2);
    raiz3->right = new Nodo(2);
    raiz3->left->left = new Nodo(3);
    raiz3->left->right = new Nodo(4);
    raiz3->right->left = new Nodo(4);
    raiz3->right->right = new Nodo(3);
    cout << "Caso 3: Árbol simétrico: " << (EsSimetrico(raiz3) ? "Es simétrico" : "No es simétrico") << endl;

    // Caso 4: Árbol no simétrico
    Nodo* raiz4 = new Nodo(1);
    raiz4->left = new Nodo(2);
    raiz4->right = new Nodo(2);
    raiz4->left->left = new Nodo(3);
    raiz4->right->left = new Nodo(4);  // Desbalance entre subárboles
    cout << "Caso 4: Árbol no simétrico: " << (EsSimetrico(raiz4) ? "Es simétrico" : "No es simétrico") << endl;

    // Caso 5: Árbol con subárboles de diferentes profundidades (no simétrico)
    Nodo* raiz5 = new Nodo(1);
    raiz5->left = new Nodo(2);
    raiz5->right = new Nodo(2);
    raiz5->left->left = new Nodo(3);
    raiz5->right->left = new Nodo(3);
    raiz5->left->left->left = new Nodo(4);  // Desbalance en la profundidad
    cout << "Caso 5: Árbol con subárboles de diferentes profundidades: " << (EsSimetrico(raiz5) ? "Es simétrico" : "No es simétrico") << endl;

    // Caso 6: Árbol con un nodo izquierdo vacío
    Nodo* raiz6 = new Nodo(1);
    raiz6->left = nullptr;
    raiz6->right = new Nodo(2);
    cout << "Caso 6: Árbol con un nodo izquierdo vacío: " << (EsSimetrico(raiz6) ? "Es simétrico" : "No es simétrico") << endl;

    // Caso 7: Árbol con un nodo derecho vacío
    Nodo* raiz7 = new Nodo(1);
    raiz7->left = new Nodo(2);
    raiz7->right = nullptr;
    cout << "Caso 7: Árbol con un nodo derecho vacío: " << (EsSimetrico(raiz7) ? "Es simétrico" : "No es simétrico") << endl;

	
	/*
    // Árbol A
    Nodo *RaizA = new Nodo(1);
    // Nivel 2
    RaizA->left = new Nodo(2);
    RaizA->right = new Nodo(2);
    // Nivel 3
    RaizA->left->left = new Nodo(3);
    RaizA->left->right = new Nodo(4);
    RaizA->right->left = new Nodo(4);
    RaizA->right->right = new Nodo(3);
    // Nivel 4
    RaizA->left->left->left = new Nodo(5);
    RaizA->left->left->right = new Nodo(6);
    RaizA->left->right->left = new Nodo(7);
    RaizA->left->right->right = new Nodo(8);
    RaizA->right->left->left = new Nodo(8);
    RaizA->right->left->right = new Nodo(7);
    RaizA->right->right->left = new Nodo(6);
    RaizA->right->right->right = new Nodo(5);

    // Árbol B
    Nodo *RaizB = new Nodo(1);
    // Nivel 2
    RaizB->left = new Nodo(2);
    RaizB->right = new Nodo(2);
    // Nivel 3
    RaizB->left->right = new Nodo(4);
    RaizB->right->right = new Nodo(4);
    // Nivel 4
    RaizB->left->right->right = new Nodo(6);
    RaizB->right->right->left = new Nodo(6);

    // Árbol C
    Nodo *RaizC = new Nodo(10);
    // Nivel 2
    RaizC->left = new Nodo(5);
    RaizC->right = new Nodo(5);
    // Nivel 3
    RaizC->left->left = new Nodo(7);
    RaizC->left->right = new Nodo(8);
    RaizC->right->left = new Nodo(8);
    RaizC->right->right = new Nodo(7);
    // Nivel 4
    RaizC->left->left->left = new Nodo(1);
    RaizC->left->left->right = new Nodo(2);
    RaizC->left->right->left = new Nodo(3);
    RaizC->left->right->right = new Nodo(4);
    RaizC->right->left->left = new Nodo(4);
    RaizC->right->left->right = new Nodo(3);
    RaizC->right->right->left = new Nodo(2);
    RaizC->right->right->right = new Nodo(1);

    // Árbol D
    Nodo *RaizD = new Nodo(10);
    // Nivel 2
    RaizD->left = new Nodo(5);
    RaizD->right = new Nodo(5);
    // Nivel 3
    RaizD->left->left = new Nodo(7);
    RaizD->right->left = new Nodo(7);
    // Nivel 4
    RaizD->left->left->left = new Nodo(1);
    RaizD->left->left->right = new Nodo(2);
    RaizD->right->left->left = new Nodo(1);
    RaizD->right->left->right = new Nodo(3);
    
    cout<<"Arbol A"<< (EsSimetrico(RaizA)?" es ":" no es ")<<"simetrico \n";
    cout<<"Arbol B"<< (EsSimetrico(RaizB)?" es ":" no es ")<<"simetrico \n";
    cout<<"Arbol C"<< (EsSimetrico(RaizC)?" es ":" no es ")<<"simetrico \n";
    cout<<"Arbol D"<< (EsSimetrico(RaizD)?" es ":" no es ")<<"simetrico \n";
    
    return 0;
    */
}
