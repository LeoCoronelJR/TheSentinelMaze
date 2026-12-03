#ifndef DUNGEON_GRAPH_H
#define DUNGEON_GRAPH_H

#include <iostream>
#include <string>
#include "List.h"
#include "../models/GameExceptions.h"

class DungeonGraph {
private:
    int numVertices;
    bool** adjMatrix;       // Matriz de adyacencia dinamica n x n
    List<int>* adjList;     // Arreglo dinamico de TUS listas con centinela nil
    std::string* roomNames; // Nombre descriptivo de cada sala

    void validateVertex(int v) const {
        if (v < 0 || v >= numVertices) {
            throw IndexOutOfBoundsException("Sala fuera de rango en DungeonGraph.");
        }
    }

    void allocateMemory(int n) {
        numVertices = n;
        adjMatrix = new bool*[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            adjMatrix[i] = new bool[numVertices];
            for (int j = 0; j < numVertices; ++j) {
                adjMatrix[i][j] = false;
            }
        }
        adjList = new List<int>[numVertices];
        roomNames = new std::string[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            roomNames[i] = "Sala " + std::to_string(i);
        }
    }

    void freeMemory() {
        if (adjMatrix != nullptr) {
            for (int i = 0; i < numVertices; ++i) {
                delete[] adjMatrix[i];
            }
            delete[] adjMatrix;
            adjMatrix = nullptr;
        }
        delete[] adjList;
        adjList = nullptr;
        delete[] roomNames;
        roomNames = nullptr;
    }

    void copyFrom(const DungeonGraph& other) {
        allocateMemory(other.numVertices);
        for (int i = 0; i < numVertices; ++i) {
            roomNames[i] = other.roomNames[i];
            adjList[i] = other.adjList[i];
            for (int j = 0; j < numVertices; ++j) {
                adjMatrix[i][j] = other.adjMatrix[i][j];
            }
        }
    }

public:
    explicit DungeonGraph(int n = 6)
        : numVertices(0), adjMatrix(nullptr), adjList(nullptr), roomNames(nullptr) {
        if (n <= 0) {
            throw InvalidActionException("El grafo debe tener al menos 1 sala.");
        }
        allocateMemory(n);
    }

    // 1. Destructor (Regla de los Tres)
    ~DungeonGraph() {
        freeMemory();
    }

    // 2. Constructor de copia profunda (Regla de los Tres)
    DungeonGraph(const DungeonGraph& other)
        : numVertices(0), adjMatrix(nullptr), adjList(nullptr), roomNames(nullptr) {
        copyFrom(other);
    }

    // 3. Operador de asignacion profunda (Regla de los Tres)
    DungeonGraph& operator=(const DungeonGraph& other) {
        if (this != &other) {
            freeMemory();
            copyFrom(other);
        }
        return *this;
    }

    int getNumVertices() const { return numVertices; }

    void setRoomName(int v, const std::string& name) {
        validateVertex(v);
        roomNames[v] = name;
    }

    std::string getRoomName(int v) const {
        validateVertex(v);
        return roomNames[v];
    }

    // Agrega pasillo sincronizando Matriz y Lista de Adyacencia
    void addEdge(int u, int v, bool undirected = true) {
        validateVertex(u);
        validateVertex(v);
        if (u == v) return; // Evita lazos hacia la misma sala

        if (!adjMatrix[u][v]) {
            adjMatrix[u][v] = true;
            adjList[u].push_back(v);
        }
        if (undirected && !adjMatrix[v][u]) {
            adjMatrix[v][u] = true;
            adjList[v].push_back(u);
        }
    }

    // Elimina pasillo sincronizando Matriz y Lista de Adyacencia
    void removeEdge(int u, int v, bool undirected = true) {
        validateVertex(u);
        validateVertex(v);

        if (adjMatrix[u][v]) {
            adjMatrix[u][v] = false;
            adjList[u].remove(v);
        }
        if (undirected && adjMatrix[v][u]) {
            adjMatrix[v][u] = false;
            adjList[v].remove(u);
        }
    }

    // Consulta en O(1) usando la Matriz de Adyacencia
    bool hasEdge(int u, int v) const {
        validateVertex(u);
        validateVertex(v);
        return adjMatrix[u][v];
    }

    // Grado del vertice (cantidad de conexiones): O(1)
    int getDegree(int v) const {
        validateVertex(v);
        return adjList[v].size();
    }

    // Encuentra la sala con mas conexiones (para ubicar al Jefe Final)
    int getMostConnectedRoom() const {
        int bestRoom = 0;
        int maxDegree = adjList[0].size();
        for (int i = 1; i < numVertices; ++i) {
            if (adjList[i].size() > maxDegree) {
                maxDegree = adjList[i].size();
                bestRoom = i;
            }
        }
        return bestRoom;
    }

    // Devuelve la lista de vecinos de la sala v
    const List<int>& getNeighbors(int v) const {
        validateVertex(v);
        return adjList[v];
    }

    // Expone la matriz para BacktrackingSolver::colorGraph (Unidad 14)
    bool** getAdjacencyMatrix() const {
        return adjMatrix;
    }

    // Muestra salidas disponibles desde la sala actual en O(deg(v))
    void printNeighbors(int v) const {
        validateVertex(v);
        std::cout << "  Salidas desde [" << v << "] " << roomNames[v] << ": ";
        if (adjList[v].isEmpty()) {
            std::cout << "(Sin salidas)" << std::endl;
            return;
        }
        Node<int>* curr = adjList[v].nil->next;
        while (curr != adjList[v].nil) {
            std::cout << "[" << curr->data << "] " << roomNames[curr->data];
            if (curr->next != adjList[v].nil) std::cout << " | ";
            curr = curr->next;
        }
        std::cout << std::endl;
    }

    // Imprime la Matriz de Adyacencia n x n
    void printMatrix() const {
        std::cout << "  Matriz de Adyacencia (" << numVertices << "x" << numVertices << "):" << std::endl;
        std::cout << "     ";
        for (int j = 0; j < numVertices; ++j) std::cout << j << " ";
        std::cout << std::endl;

        for (int i = 0; i < numVertices; ++i) {
            std::cout << "  " << i << ": ";
            for (int j = 0; j < numVertices; ++j) {
                std::cout << (adjMatrix[i][j] ? 1 : 0) << " ";
            }
            std::cout << std::endl;
        }
    }

    // Imprime las Listas de Adyacencia y el grado de cada vertice
    void printAdjacencyLists() const {
        std::cout << "  Listas de Adyacencia:" << std::endl;
        for (int i = 0; i < numVertices; ++i) {
            std::cout << "  [" << i << "] " << roomNames[i]
                      << " (grado=" << adjList[i].size() << ") -> ";
            Node<int>* curr = adjList[i].nil->next;
            while (curr != adjList[i].nil) {
                std::cout << curr->data;
                if (curr->next != adjList[i].nil) std::cout << " -> ";
                curr = curr->next;
            }
            std::cout << std::endl;
        }
    }
};

#endif // DUNGEON_GRAPH_H