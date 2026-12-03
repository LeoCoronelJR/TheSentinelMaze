#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include <iostream>
#include "../models/GameExceptions.h"

template <typename Comparable>
class BinarySearchTree {
private:
    struct BinaryNode {
        Comparable element;
        BinaryNode* left;
        BinaryNode* right;

        BinaryNode(const Comparable& theElement,
                   BinaryNode* lt = nullptr,
                   BinaryNode* rt = nullptr)
            : element(theElement), left(lt), right(rt) {}
    };

    BinaryNode* root;

    // Insertar recursivamente (t pasado por referencia a puntero: *&)
    void insert(const Comparable& x, BinaryNode*& t) {
        if (t == nullptr) {
            t = new BinaryNode(x, nullptr, nullptr);
        } else if (x < t->element) {
            insert(x, t->left);
        } else if (t->element < x) {
            insert(x, t->right);
        } else {
            // Duplicado (ni x < t->element ni t->element < x): se ignora
        }
    }

    // Eliminar recursivamente cubriendo los 3 casos (0, 1 o 2 hijos)
    void remove(const Comparable& x, BinaryNode*& t) {
        if (t == nullptr) {
            return; // Elemento no encontrado
        }
        if (x < t->element) {
            remove(x, t->left);
        } else if (t->element < x) {
            remove(x, t->right);
        } else if (t->left != nullptr && t->right != nullptr) {
            // Caso 3: Dos hijos -> sustituir por el minimo del subarbol derecho
            t->element = findMin(t->right)->element;
            remove(t->element, t->right);
        } else {
            // Casos 1 y 2: Hoja (0 hijos) o 1 solo hijo
            BinaryNode* oldNode = t;
            t = (t->left != nullptr) ? t->left : t->right;
            delete oldNode;
        }
    }

    // Buscar minimo recursivamente (siempre ir a la izquierda)
    BinaryNode* findMin(BinaryNode* t) const {
        if (t == nullptr) {
            return nullptr;
        }
        if (t->left == nullptr) {
            return t;
        }
        return findMin(t->left);
    }

    // Buscar maximo iterativamente (siempre ir a la derecha)
    BinaryNode* findMax(BinaryNode* t) const {
        if (t != nullptr) {
            while (t->right != nullptr) {
                t = t->right;
            }
        }
        return t;
    }

    // Busqueda recursiva usando solo el operador <
    bool contains(const Comparable& x, BinaryNode* t) const {
        if (t == nullptr) {
            return false;
        } else if (x < t->element) {
            return contains(x, t->left);
        } else if (t->element < x) {
            return contains(x, t->right);
        } else {
            return true; // Coincidencia exacta
        }
    }

    // Liberar memoria en Postorder (primero hijos, luego padre)
    void makeEmpty(BinaryNode*& t) {
        if (t != nullptr) {
            makeEmpty(t->left);
            makeEmpty(t->right);
            delete t;
        }
        t = nullptr;
    }

    // Imprimir en Inorder (Izquierda -> Raiz -> Derecha = orden ascendente)
    void printTree(BinaryNode* t, std::ostream& out) const {
        if (t != nullptr) {
            printTree(t->left, out);
            out << "  - " << t->element << std::endl;
            printTree(t->right, out);
        }
    }

    // Clonar subarbol recursivamente (para copia profunda)
    BinaryNode* clone(BinaryNode* t) const {
        if (t == nullptr) {
            return nullptr;
        }
        return new BinaryNode(t->element, clone(t->left), clone(t->right));
    }

    // Contar nodos recursivamente
    int countNodes(BinaryNode* t) const {
        if (t == nullptr) {
            return 0;
        }
        return 1 + countNodes(t->left) + countNodes(t->right);
    }

public:
    BinarySearchTree() : root(nullptr) {}

    // 1. Destructor (Regla de los Tres)
    ~BinarySearchTree() {
        makeEmpty();
    }

    // 2. Constructor de copia profunda (Regla de los Tres)
    BinarySearchTree(const BinarySearchTree& rhs) : root(nullptr) {
        root = clone(rhs.root);
    }

    // 3. Operador de asignacion profunda (Regla de los Tres)
    BinarySearchTree& operator=(const BinarySearchTree& rhs) {
        if (this != &rhs) {
            makeEmpty();
            root = clone(rhs.root);
        }
        return *this;
    }

    bool isEmpty() const { return root == nullptr; }
    int size() const { return countNodes(root); }

    const Comparable& findMin() const {
        if (isEmpty()) {
            throw EmptyStructureException("No se puede buscar findMin() en un BST vacio.");
        }
        return findMin(root)->element;
    }

    const Comparable& findMax() const {
        if (isEmpty()) {
            throw EmptyStructureException("No se puede buscar findMax() en un BST vacio.");
        }
        return findMax(root)->element;
    }

    bool contains(const Comparable& x) const {
        return contains(x, root);
    }

    void insert(const Comparable& x) {
        insert(x, root);
    }

    void remove(const Comparable& x) {
        remove(x, root);
    }

    void makeEmpty() {
        makeEmpty(root);
    }

    void printTree(std::ostream& out = std::cout) const {
        if (isEmpty()) {
            out << "  (Arbol vacio)" << std::endl;
        } else {
            printTree(root, out);
        }
    }
};

#endif // BINARY_SEARCH_TREE_H