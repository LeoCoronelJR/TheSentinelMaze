#ifndef LIST_H
#define LIST_H

#include <iostream>
#include "../models/GameExceptions.h"

template <typename T>
class Node {
public:
    T data;
    Node<T>* prev;
    Node<T>* next;

    Node(const T& d = T{}, Node<T>* p = nullptr, Node<T>* n = nullptr)
        : data(d), prev(p), next(n) {}
};

template <typename T>
class List {
public:
    int theSize;
    Node<T>* nil; // Nodo centinela unico (circular)

    void init() {
        theSize = 0;
        nil = new Node<T>();
        nil->next = nil;
        nil->prev = nil;
    }

    // Constructor por defecto
    List() {
        init();
    }

    // 1. Destructor (Regla de los Tres): libera todos los nodos reales Y el centinela
    ~List() {
        clear();
        delete nil;
        nil = nullptr;
    }

    // 2. Constructor de copia profunda (Regla de los Tres)
    List(const List<T>& other) {
        init();
        Node<T>* c = other.nil->next;
        while (c != other.nil) {
            push_back(c->data);
            c = c->next;
        }
    }

    // 3. Operador de asignacion profunda (Regla de los Tres)
    List<T>& operator=(const List<T>& other) {
        if (this != &other) {
            clear();
            Node<T>* c = other.nil->next;
            while (c != other.nil) {
                push_back(c->data);
                c = c->next;
            }
        }
        return *this;
    }

    // Elimina todos los nodos reales pero conserva el centinela 'nil' intacto
    void clear() {
        Node<T>* c = nil->next;
        while (c != nil) {
            Node<T>* nextNode = c->next;
            delete c;
            c = nextNode;
        }
        nil->next = nil;
        nil->prev = nil;
        theSize = 0;
    }

    bool isEmpty() const { return theSize == 0; }
    int size() const { return theSize; }

    // Insertar al final en O(1)
    void push_back(const T& x) {
        Node<T>* z = new Node<T>(x, nil->prev, nil);
        nil->prev->next = z;
        nil->prev = z;
        theSize++;
    }

    // Alias de push_back (para mantener compatibilidad con la especificacion)
    void append(const T& x) {
        push_back(x);
    }

    // Insertar al inicio en O(1)
    void push_front(const T& x) {
        Node<T>* z = new Node<T>(x, nil, nil->next);
        nil->next->prev = z;
        nil->next = z;
        theSize++;
    }

    // Eliminar un nodo especifico por puntero en O(1)
    void delete_node(Node<T>* z) {
        if (z == nullptr || z == nil) {
            throw InvalidActionException("No se puede eliminar un nodo nulo o el centinela.");
        }
        z->prev->next = z->next;
        z->next->prev = z->prev;
        delete z;
        theSize--;
    }

    // Extraer y retornar el primer elemento en O(1)
    T pop_front() {
        if (isEmpty()) {
            throw EmptyStructureException("No se puede hacer pop_front en una lista vacia.");
        }
        Node<T>* first = nil->next;
        T savedData = first->data;
        delete_node(first);
        return savedData;
    }

    // Buscar un elemento usando operator== : O(n)
    Node<T>* search(const T& target) const {
        Node<T>* c = nil->next;
        while (c != nil) {
            if (c->data == target) {
                return c;
            }
            c = c->next;
        }
        return nullptr;
    }

    bool contains(const T& target) const {
        return search(target) != nullptr;
    }

    // Buscar y eliminar la primera coincidencia (util para HashTable y Graph)
    bool remove(const T& target) {
        Node<T>* found = search(target);
        if (found == nullptr) {
            return false;
        }
        delete_node(found);
        return true;
    }

    // Recalcular theSize recorriendo el anillo
    void updateSize() {
        int count = 0;
        Node<T>* c = nil->next;
        while (c != nil) {
            count++;
            c = c->next;
        }
        theSize = count;
    }

    // Intercambiar un nodo 'p' con su vecino siguiente 'p->next' en O(1)
    void swapAdjacent(Node<T>* p) {
        if (p == nullptr || p == nil || p->next == nil) {
            throw InvalidActionException("No existe un nodo adyacente siguiente para intercambiar.");
        }
        Node<T>* prevNode = p->prev;
        Node<T>* q = p->next;
        Node<T>* nextNode = q->next;

        prevNode->next = q;
        q->prev = prevNode;

        q->next = p;
        p->prev = q;

        p->next = nextNode;
        nextNode->prev = p;
    }

    // Unir toda la lista 'source' al final de 'this' en O(1) y vaciar 'source'
    void combine(List<T>& source) {
        if (this == &source || source.isEmpty()) {
            return;
        }
        // Acto 1: Conectar nuestro ultimo nodo con el primero de source
        nil->prev->next = source.nil->next;
        source.nil->next->prev = nil->prev;

        // Acto 2: Conectar el ultimo nodo de source con nuestro centinela nil
        nil->prev = source.nil->prev;
        source.nil->prev->next = nil;

        // Acto 3: Vaciar source apuntando su centinela a si mismo y actualizar tamanios
        source.nil->next = source.nil;
        source.nil->prev = source.nil;
        theSize += source.theSize;
        source.theSize = 0;
    }

    // Imprimir todos los elementos de la lista
    void print() const {
        if (isEmpty()) {
            std::cout << "  (Lista vacia)" << std::endl;
            return;
        }
        Node<T>* c = nil->next;
        int idx = 1;
        while (c != nil) {
            std::cout << "  " << idx << ". " << c->data << std::endl;
            c = c->next;
            idx++;
        }
    }
};

#endif // LIST_H