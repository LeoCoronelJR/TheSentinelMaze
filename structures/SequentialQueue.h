#ifndef SEQUENTIAL_QUEUE_H
#define SEQUENTIAL_QUEUE_H

#include <iostream>
#include "../models/GameExceptions.h"

template <typename T>
class SequentialQueue {
private:
    int theSize;     // Cantidad actual de elementos en la cola
    int theCapacity; // Capacidad maxima del arreglo circular
    int head;        // Indice del primer elemento (de donde sale en dequeue)
    int tail;        // Indice de la proxima casilla libre (donde entra en enqueue)
    T* objects;      // Arreglo dinamico en el Heap

public:
    // Constructor por defecto con capacidad inicial (por defecto 100, como en el curso)
    explicit SequentialQueue(int initCap = 100)
        : theSize(0),
          theCapacity(initCap > 0 ? initCap : 100),
          head(0),
          tail(0),
          objects(nullptr) {
        objects = new T[theCapacity];
    }

    // 1. Destructor (Regla de los Tres)
    ~SequentialQueue() {
        delete[] objects;
        objects = nullptr;
    }

    // 2. Constructor de copia profunda respetando el desplazamiento circular de head
    SequentialQueue(const SequentialQueue<T>& rhs)
        : theSize(rhs.theSize),
          theCapacity(rhs.theCapacity),
          head(0),
          tail(rhs.theSize % rhs.theCapacity),
          objects(new T[rhs.theCapacity]) {
        for (int k = 0; k < theSize; ++k) {
            objects[k] = rhs.objects[(rhs.head + k) % rhs.theCapacity];
        }
    }

    // 3. Operador de asignacion profunda (Regla de los Tres)
    SequentialQueue<T>& operator=(const SequentialQueue<T>& rhs) {
        if (this != &rhs) {
            T* newObjects = new T[rhs.theCapacity];
            for (int k = 0; k < rhs.theSize; ++k) {
                newObjects[k] = rhs.objects[(rhs.head + k) % rhs.theCapacity];
            }
            delete[] objects;
            objects = newObjects;
            theSize = rhs.theSize;
            theCapacity = rhs.theCapacity;
            head = 0;
            tail = theSize % theCapacity;
        }
        return *this;
    }

    // Insertar al final en O(1) con wraparound y control de Overflow
    void enqueue(const T& x) {
        if (theSize == theCapacity) {
            throw InvalidActionException("Overflow: la cola circular esta llena.");
        }
        objects[tail] = x;
        tail = (tail + 1) % theCapacity; // Wraparound circular
        theSize++;
    }

    // Eliminar y retornar el frente en O(1) con wraparound y control de Underflow
    T dequeue() {
        if (theSize == 0) {
            throw EmptyStructureException("Underflow: no se puede hacer dequeue() en una cola vacia.");
        }
        T temp = objects[head];
        head = (head + 1) % theCapacity; // Wraparound circular
        theSize--;
        return temp;
    }

    // Consultar el frente sin sacarlo: O(1)
    const T& front() const {
        if (theSize == 0) {
            throw EmptyStructureException("No se puede consultar front() en una cola vacia.");
        }
        return objects[head];
    }

    bool empty() const { return theSize == 0; }
    bool isEmpty() const { return theSize == 0; }
    bool isFull() const { return theSize == theCapacity; }
    int size() const { return theSize; }
    int capacity() const { return theCapacity; }
    int getHead() const { return head; }
    int getTail() const { return tail; }

    void clear() {
        theSize = 0;
        head = 0;
        tail = 0;
    }

    // Imprime la cola en su orden FIFO logico real (desde head dando la vuelta)
    void print() const {
        if (theSize == 0) {
            std::cout << "  (Cola vacia)" << std::endl;
            return;
        }
        std::cout << "  [FRENTE] ";
        for (int k = 0; k < theSize; ++k) {
            int idx = (head + k) % theCapacity;
            std::cout << objects[idx];
            if (k < theSize - 1) std::cout << " -> ";
        }
        std::cout << " [FINAL]" << std::endl;
    }
};

#endif // SEQUENTIAL_QUEUE_H