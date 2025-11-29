#include <iostream>
#include <vector>
#include <queue>
#include <SFML/Graphics.hpp>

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
            new_vec[parent] = new_vec[i] + new_vec[i - 1];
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

    ////////////////////////////////////////////////////////////////////////////////////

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



struct VisualNode {
    nodo* ref;
    float x, y;
};

void drawTree(sf::RenderWindow& window, nodo* node, float x, float y, float xOffset, std::vector<VisualNode>& nodes) {
    if (!node) return;

    // Dibujar subárbol izquierdo
    if (node->left) {
        drawTree(window, node->left, x - xOffset, y + 80, xOffset / 2, nodes);
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, y), sf::Color::White),
            sf::Vertex(sf::Vector2f(x - xOffset, y + 80), sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);
    }

    // Dibujar subárbol derecho
    if (node->right) {
        drawTree(window, node->right, x + xOffset, y + 80, xOffset / 2, nodes);
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, y), sf::Color::White),
            sf::Vertex(sf::Vector2f(x + xOffset, y + 80), sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);
    }

    // Guardar nodo para dibujar después
    nodes.push_back({ node, x, y });
}

void drawNodes(sf::RenderWindow& window, const std::vector<VisualNode>& nodes, sf::Font& font) {
    for (const auto& vn : nodes) {
        // Dibujar círculo
        sf::CircleShape circle(20);
        circle.setFillColor(sf::Color(100, 100, 255));
        circle.setOrigin(20, 20);
        circle.setPosition(vn.x, vn.y);
        window.draw(circle);

        // Dibujar texto
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(16);
        text.setString(std::to_string(vn.ref->val));
        text.setFillColor(sf::Color::White);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.width / 2, bounds.height / 2);
        text.setPosition(vn.x, vn.y - 8);
        window.draw(text);
    }
}

void visualizarArbol(nodo* root) {
    sf::RenderWindow window(sf::VideoMode(1000, 600), "Árbol Binario");
    sf::Font font;

    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "No se pudo cargar la fuente arial.ttf\n";
        std::cerr << "Intenta usar otra fuente como: C:/Windows/Fonts/arial.ttf\n";
        return;
    }

    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color(30, 30, 30));

        std::vector<VisualNode> nodes;
        drawTree(window, root, 500, 50, 200, nodes);
        drawNodes(window, nodes, font);

        window.display();
    }
}


int main()
{
    btree tree;

    std::vector<int> vec = { 2,4,7,9,10,15,3,25,38,74,1,5,10,13,11,35 };

    // forma 1
    tree.root = tree.CreaArbol(&vec[0], &vec[vec.size() - 1]);
    tree.print(tree.root);

    std::cout << "\n\n";

    visualizarArbol(tree.root);


    // forma 2
    /*
    btree tree2;
    std::vector<int> vec2 = { 2,4,7,9,10,15,3,25,38,74,1,5,10,13,11,35 };
    tree2.sum(vec2);
    tree2.print(tree2.root);
    std::cout << "\n\n";
    visualizarArbol(tree2.root);
    */
}