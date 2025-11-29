#include <iostream>
#include <vector>
#include <stack>
#include <SFML/Graphics.hpp>

enum Color { RED, BLACK };

template<class T>
struct RBNode {
    T valor;
    RBNode<T>* nodos[2]; // [0] = left, [1] = right
    RBNode<T>* parent;
    Color color;

    RBNode(T val) : valor(val), color(RED), parent(nullptr) {
        nodos[0] = nodos[1] = nullptr;
    }
};

template<class T>
struct RedBlackTree {
    RBNode<T>* root = nullptr;

    void rotateLeft(RBNode<T>* n) {
        RBNode<T>* temp = n->nodos[1];
        n->nodos[1] = temp->nodos[0];

        if (temp->nodos[0] != nullptr)
            temp->nodos[0]->parent = n;

        temp->parent = n->parent;

        if (n->parent == nullptr)
            root = temp;
        else if (n == n->parent->nodos[0])
            n->parent->nodos[0] = temp;
        else
            n->parent->nodos[1] = temp;

        temp->nodos[0] = n;
        n->parent = temp;
    }

    void rotateRight(RBNode<T>* n) {
        RBNode<T>* temp = n->nodos[0];
        n->nodos[0] = temp->nodos[1];

        if (temp->nodos[1] != nullptr)
            temp->nodos[1]->parent = n;

        temp->parent = n->parent;

        if (n->parent == nullptr)
            root = temp;
        else if (n == n->parent->nodos[1])
            n->parent->nodos[1] = temp;
        else
            n->parent->nodos[0] = temp;

        temp->nodos[1] = n;
        n->parent = temp;
    }

    void fixInsert(RBNode<T>* node) {
        while (node != root && node->parent->color == RED) {
            if (node->parent == node->parent->parent->nodos[0]) {
                RBNode<T>* uncle = node->parent->parent->nodos[1];

                if (uncle != nullptr && uncle->color == RED) {
                    node->parent->color = BLACK;
                    uncle->color = BLACK;
                    node->parent->parent->color = RED;
                    node = node->parent->parent;
                }
                else {
                    if (node == node->parent->nodos[1]) {
                        node = node->parent;
                        rotateLeft(node);
                    }
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    rotateRight(node->parent->parent);
                }
            }
            else {
                RBNode<T>* uncle = node->parent->parent->nodos[0];

                if (uncle != nullptr && uncle->color == RED) {
                    node->parent->color = BLACK;
                    uncle->color = BLACK;
                    node->parent->parent->color = RED;
                    node = node->parent->parent;
                }
                else {
                    if (node == node->parent->nodos[0]) {
                        node = node->parent;
                        rotateRight(node);
                    }
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    rotateLeft(node->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void insert(T val) {
        RBNode<T>* newNode = new RBNode<T>(val);

        if (!root) {
            root = newNode;
            root->color = BLACK;
            return;
        }

        RBNode<T>* current = root;
        RBNode<T>* parent = nullptr;

        while (current != nullptr) {
            parent = current;
            if (val < current->valor)
                current = current->nodos[0];
            else if (val > current->valor)
                current = current->nodos[1];
            else { // duplicados
                delete newNode;
                return; 
            }
        }

        newNode->parent = parent;
        if (val < parent->valor)
            parent->nodos[0] = newNode;
        else
            parent->nodos[1] = newNode;

        fixInsert(newNode);
    }

    RBNode<T>* minimum(RBNode<T>* node) {
        while (node->nodos[0] != nullptr)
            node = node->nodos[0];
        return node;
    }

    void transplant(RBNode<T>* u, RBNode<T>* v) {
        if (u->parent == nullptr)
            root = v;
        else if (u == u->parent->nodos[0])
            u->parent->nodos[0] = v;
        else
            u->parent->nodos[1] = v;

        if (v != nullptr)
            v->parent = u->parent;
    }

    void fixDelete(RBNode<T>* x, RBNode<T>* xParent) {
        while (x != root && (x == nullptr || x->color == BLACK)) {
            if (x == xParent->nodos[0]) {
                RBNode<T>* w = xParent->nodos[1];

                if (w->color == RED) {
                    w->color = BLACK;
                    xParent->color = RED;
                    rotateLeft(xParent);
                    w = xParent->nodos[1];
                }

                if ((w->nodos[0] == nullptr || w->nodos[0]->color == BLACK) &&
                    (w->nodos[1] == nullptr || w->nodos[1]->color == BLACK)) {
                    w->color = RED;
                    x = xParent;
                    xParent = x->parent;
                }
                else {
                    if (w->nodos[1] == nullptr || w->nodos[1]->color == BLACK) {
                        if (w->nodos[0] != nullptr)
                            w->nodos[0]->color = BLACK;
                        w->color = RED;
                        rotateRight(w);
                        w = xParent->nodos[1];
                    }
                    w->color = xParent->color;
                    xParent->color = BLACK;
                    if (w->nodos[1] != nullptr)
                        w->nodos[1]->color = BLACK;
                    rotateLeft(xParent);
                    x = root;
                }
            }
            else {
                RBNode<T>* w = xParent->nodos[0];

                if (w->color == RED) {
                    w->color = BLACK;
                    xParent->color = RED;
                    rotateRight(xParent);
                    w = xParent->nodos[0];
                }

                if ((w->nodos[1] == nullptr || w->nodos[1]->color == BLACK) &&
                    (w->nodos[0] == nullptr || w->nodos[0]->color == BLACK)) {
                    w->color = RED;
                    x = xParent;
                    xParent = x->parent;
                }
                else {
                    if (w->nodos[0] == nullptr || w->nodos[0]->color == BLACK) {
                        if (w->nodos[1] != nullptr)
                            w->nodos[1]->color = BLACK;
                        w->color = RED;
                        rotateLeft(w);
                        w = xParent->nodos[0];
                    }
                    w->color = xParent->color;
                    xParent->color = BLACK;
                    if (w->nodos[0] != nullptr)
                        w->nodos[0]->color = BLACK;
                    rotateRight(xParent);
                    x = root;
                }
            }
        }
        if (x != nullptr)
            x->color = BLACK;
    }

    RBNode<T>* search(T val) {
        RBNode<T>* current = root;
        while (current != nullptr && current->valor != val) {
            if (val < current->valor)
                current = current->nodos[0];
            else
                current = current->nodos[1];
        }
        return current;
    }

    void remove(T val) {
        RBNode<T>* z = search(val);
        if (!z) return;

        RBNode<T>* y = z;
        RBNode<T>* x;
        RBNode<T>* xParent;
        Color yOriginalColor = y->color;

        if (z->nodos[0] == nullptr) {
            x = z->nodos[1];
            xParent = z->parent;
            transplant(z, z->nodos[1]);
        }
        else if (z->nodos[1] == nullptr) {
            x = z->nodos[0];
            xParent = z->parent;
            transplant(z, z->nodos[0]);
        }
        else {
            y = minimum(z->nodos[1]);
            yOriginalColor = y->color;
            x = y->nodos[1];

            if (y->parent == z) {
                xParent = y;
            }
            else {
                xParent = y->parent;
                transplant(y, y->nodos[1]);
                y->nodos[1] = z->nodos[1];
                y->nodos[1]->parent = y;
            }

            transplant(z, y);
            y->nodos[0] = z->nodos[0];
            y->nodos[0]->parent = y;
            y->color = z->color;
        }

        delete z;

        if (yOriginalColor == BLACK && root != nullptr)
            fixDelete(x, xParent);
    }

    void preorder(RBNode<T>* n) {
        if (!n) return;
        std::cout << n->valor << "(" << (n->color == RED ? "R" : "B") << ") ";
        preorder(n->nodos[0]);
        preorder(n->nodos[1]);
    }
};

template<class T>
struct VisualNode {
    RBNode<T>* ref;
    float x, y;
};

template<class T>
void drawTree(sf::RenderWindow& window, RBNode<T>* node, float x, float y, float xOffset, std::vector<VisualNode<T>>& nodes) {
    if (!node) return;
    if (node->nodos[0])
        drawTree(window, node->nodos[0], x - xOffset, y + 80, xOffset / 2, nodes);
    if (node->nodos[1])
        drawTree(window, node->nodos[1], x + xOffset, y + 80, xOffset / 2, nodes);
    nodes.push_back({ node, x, y });
    if (node->nodos[0]) {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, y), sf::Color::White),
            sf::Vertex(sf::Vector2f(x - xOffset, y + 80), sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);
    }
    if (node->nodos[1]) {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, y), sf::Color::White),
            sf::Vertex(sf::Vector2f(x + xOffset, y + 80), sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);
    }
}

template<class T>
void drawNodes(sf::RenderWindow& window, const std::vector<VisualNode<T>>& nodes, sf::Font& font) {
    for (auto& vn : nodes) {
        sf::CircleShape circle(20);
        if (vn.ref->color == RED)
            circle.setFillColor(sf::Color(220, 50, 50));
        else
            circle.setFillColor(sf::Color(50, 50, 50));
        circle.setOrigin(20, 20);
        circle.setPosition(vn.x, vn.y);
        window.draw(circle);
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(16);
        text.setString(std::to_string(vn.ref->valor));
        text.setFillColor(sf::Color::White);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.width / 2, bounds.height / 2);
        text.setPosition(vn.x, vn.y - 8);
        window.draw(text);
    }
}

template<class T>
void visualizarArbol(RBNode<T>* root) {
    sf::RenderWindow window(sf::VideoMode(1000, 600), "Red-Black Tree");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "No se pudo cargar la fuente.\n";
        return;
    }
    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();
        }
        window.clear();
        std::vector<VisualNode<T>> nodes;
        drawTree(window, root, 500, 50, 200, nodes);
        drawNodes(window, nodes, font);
        window.display();
    }
}

int main()
{
    RedBlackTree<int> rbt;
    rbt.insert(1);
    rbt.insert(8);
    rbt.insert(3);
    rbt.insert(7);
    rbt.insert(2);
    rbt.insert(9);
    rbt.insert(4);
    rbt.insert(5);
    rbt.insert(6);

    std::cout << "Preorder: ";
    rbt.preorder(rbt.root);
    std::cout << "\n\n";

    visualizarArbol(rbt.root);

    return 0;
}