#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <cstddef>
#include <iostream>
#include <string>
#include "List.h"
#include "../models/Item.h"
#include "../models/GameExceptions.h"

// Functor de hash propio (evita conflictos con std::hash y sigue el patron del curso)
template <typename Key>
struct CustomHash {
    std::size_t operator()(const Key& k) const {
        return static_cast<std::size_t>(k);
    }
};

// Especializacion para int
template <>
struct CustomHash<int> {
    std::size_t operator()(int k) const {
        return static_cast<std::size_t>(k < 0 ? -k : k);
    }
};

// Especializacion para std::string (hash polinomico base 37)
template <>
struct CustomHash<std::string> {
    std::size_t operator()(const std::string& key) const {
        std::size_t hashVal = 0;
        for (std::size_t i = 0; i < key.length(); ++i) {
            hashVal = 37 * hashVal + static_cast<unsigned char>(key[i]);
        }
        return hashVal;
    }
};

// Especializacion para Item usando su codigo unico (ej. "ESP01")
template <>
struct CustomHash<Item> {
    std::size_t operator()(const Item& item) const {
        CustomHash<std::string> strHash;
        return strHash(item.getCode());
    }
};

template <typename HashedObj>
class HashTable {
private:
    List<HashedObj>* theLists; // Arreglo dinamico de TUS listas con centinela nil
    int tableSize;             // Numero de cubetas (siempre primo)
    int currentSize;           // Total de elementos almacenados

    static bool isPrime(int n) {
        if (n <= 1) return false;
        if (n == 2 || n == 3) return true;
        if (n % 2 == 0) return false;
        for (int i = 3; i * i <= n; i += 2) {
            if (n % i == 0) return false;
        }
        return true;
    }

    static int nextPrime(int n) {
        if (n <= 2) return 2;
        if (n % 2 == 0) n++;
        while (!isPrime(n)) {
            n += 2;
        }
        return n;
    }

    // Convierte un objeto en un indice valido [0, tableSize - 1]
    std::size_t myhash(const HashedObj& x) const {
        CustomHash<HashedObj> hf;
        return hf(x) % static_cast<std::size_t>(tableSize);
    }

    // Duplica la tabla al siguiente primo y reubica todos los elementos
    void rehash() {
        List<HashedObj>* oldLists = theLists;
        int oldTableSize = tableSize;

        tableSize = nextPrime(2 * oldTableSize);
        theLists = new List<HashedObj>[tableSize];
        currentSize = 0;

        for (int i = 0; i < oldTableSize; ++i) {
            Node<HashedObj>* curr = oldLists[i].nil->next;
            while (curr != oldLists[i].nil) {
                insert(curr->data);
                curr = curr->next;
            }
        }
        delete[] oldLists;
    }

public:
    explicit HashTable(int size = 11)
        : theLists(nullptr),
          tableSize(nextPrime(size > 2 ? size : 11)),
          currentSize(0) {
        theLists = new List<HashedObj>[tableSize];
    }

    // 1. Destructor (Regla de los Tres): delete[] invoca ~List() en cada cubeta
    ~HashTable() {
        delete[] theLists;
        theLists = nullptr;
    }

    // 2. Constructor de copia profunda (Regla de los Tres)
    HashTable(const HashTable& other)
        : theLists(new List<HashedObj>[other.tableSize]),
          tableSize(other.tableSize),
          currentSize(other.currentSize) {
        for (int i = 0; i < tableSize; ++i) {
            theLists[i] = other.theLists[i]; // Usa operator= profundo de List<T>
        }
    }

    // 3. Operador de asignacion profunda (Regla de los Tres)
    HashTable& operator=(const HashTable& other) {
        if (this != &other) {
            List<HashedObj>* newLists = new List<HashedObj>[other.tableSize];
            for (int i = 0; i < other.tableSize; ++i) {
                newLists[i] = other.theLists[i];
            }
            delete[] theLists;
            theLists = newLists;
            tableSize = other.tableSize;
            currentSize = other.currentSize;
        }
        return *this;
    }

    void makeEmpty() {
        for (int i = 0; i < tableSize; ++i) {
            theLists[i].clear();
        }
        currentSize = 0;
    }

    bool contains(const HashedObj& x) const {
        const List<HashedObj>& whichList = theLists[myhash(x)];
        return whichList.contains(x);
    }

    // Recupera el objeto completo en O(1) promedio a partir de una clave
    const HashedObj& find(const HashedObj& key) const {
        const List<HashedObj>& whichList = theLists[myhash(key)];
        Node<HashedObj>* found = whichList.search(key);
        if (found == nullptr) {
            throw InvalidActionException("Elemento no encontrado en la HashTable.");
        }
        return found->data;
    }

    bool insert(const HashedObj& x) {
        List<HashedObj>& whichList = theLists[myhash(x)];
        if (whichList.contains(x)) {
            return false; // Evita duplicados
        }
        whichList.push_back(x);
        if (++currentSize > tableSize) {
            rehash();
        }
        return true;
    }

    bool remove(const HashedObj& x) {
        List<HashedObj>& whichList = theLists[myhash(x)];
        if (!whichList.remove(x)) {
            return false;
        }
        --currentSize;
        return true;
    }

    int size() const { return currentSize; }
    int getTableSize() const { return tableSize; }
    bool isEmpty() const { return currentSize == 0; }
    double loadFactor() const {
        return static_cast<double>(currentSize) / static_cast<double>(tableSize);
    }

    // Imprime la distribucion de cubetas para verificar colisiones y demostracion
    void printTable() const {
        std::cout << "  Tabla Hash (elementos=" << currentSize
                  << ", cubetas=" << tableSize
                  << ", factor de carga=" << loadFactor() << "):" << std::endl;
        for (int i = 0; i < tableSize; ++i) {
            std::cout << "  [" << i << "] -> ";
            if (theLists[i].isEmpty()) {
                std::cout << "(vacia)" << std::endl;
            } else {
                Node<HashedObj>* curr = theLists[i].nil->next;
                while (curr != theLists[i].nil) {
                    std::cout << curr->data;
                    if (curr->next != theLists[i].nil) std::cout << "  ==>  ";
                    curr = curr->next;
                }
                std::cout << std::endl;
            }
        }
    }
};

#endif // HASH_TABLE_H