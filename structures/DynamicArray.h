#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iostream>
#include "../models/GameExceptions.h"

template <typename T>
class DynamicArray {
private:
    T* data;
    int currentSize;
    int capacity;

    // Duplica (o ajusta) la memoria dinamica en el Heap
    void resize(int newCapacity) {
        T* newData = new T[newCapacity];
        for (int i = 0; i < currentSize; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Constructor
    explicit DynamicArray(int initialCapacity = 4)
        : data(nullptr),
          currentSize(0),
          capacity(initialCapacity > 0 ? initialCapacity : 4) {
        data = new T[capacity];
    }

    // 1. Destructor (Regla de los Tres)
    ~DynamicArray() {
        delete[] data;
        data = nullptr;
    }

    // 2. Constructor de copia profunda (Regla de los Tres)
    DynamicArray(const DynamicArray& other)
        : data(new T[other.capacity]),
          currentSize(other.currentSize),
          capacity(other.capacity) {
        for (int i = 0; i < currentSize; ++i) {
            data[i] = other.data[i];
        }
    }

    // 3. Operador de asignacion con copia profunda (Regla de los Tres)
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) { // Evita autodestruirse en a = a
            T* newData = new T[other.capacity];
            for (int i = 0; i < other.currentSize; ++i) {
                newData[i] = other.data[i];
            }
            delete[] data;
            data = newData;
            currentSize = other.currentSize;
            capacity = other.capacity;
        }
        return *this;
    }

    // Agregar elemento al final: O(1) amortizado
    void pushBack(const T& value) {
        if (currentSize == capacity) {
            resize(capacity * 2);
        }
        data[currentSize] = value;
        currentSize++;
    }

    // Eliminar elemento en un indice desplazando a la izquierda: O(n)
    void removeAt(int index) {
        if (index < 0 || index >= currentSize) {
            throw IndexOutOfBoundsException("No se puede eliminar: indice fuera de rango.");
        }
        for (int i = index; i < currentSize - 1; ++i) {
            data[i] = data[i + 1];
        }
        currentSize--;
    }

    // Acceso con validacion de limites
    T& get(int index) {
        if (index < 0 || index >= currentSize) {
            throw IndexOutOfBoundsException("Acceso invalido en DynamicArray.");
        }
        return data[index];
    }

    const T& get(int index) const {
        if (index < 0 || index >= currentSize) {
            throw IndexOutOfBoundsException("Acceso constante invalido en DynamicArray.");
        }
        return data[index];
    }

    // Sobrecarga de [] para usarlo como arreglo nativo arr[i] con seguridad
    T& operator[](int index) {
        return get(index);
    }

    const T& operator[](int index) const {
        return get(index);
    }

    int size() const { return currentSize; }
    int getCapacity() const { return capacity; }
    bool isEmpty() const { return currentSize == 0; }
    void clear() { currentSize = 0; }

    void print() const {
        if (currentSize == 0) {
            std::cout << "(Arreglo vacio)" << std::endl;
            return;
        }
        for (int i = 0; i < currentSize; ++i) {
            std::cout << "  [" << i << "] " << data[i] << std::endl;
        }
    }
};

#endif // DYNAMIC_ARRAY_H