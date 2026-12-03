#ifndef GAME_EXCEPTIONS_H
#define GAME_EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Clase base para todas las excepciones del juego
class GameException : public std::runtime_error {
public:
    explicit GameException(const std::string& message)
        : std::runtime_error(message) {}
};

// Error al intentar sacar (pop/dequeue) o leer de una estructura vacia
class EmptyStructureException : public GameException {
public:
    explicit EmptyStructureException(const std::string& message)
        : GameException("[Estructura Vacia] " + message) {}
};

// Error al acceder a un indice invalido en DynamicArray, Queue o Graph
class IndexOutOfBoundsException : public GameException {
public:
    explicit IndexOutOfBoundsException(const std::string& message)
        : GameException("[Indice Fuera de Rango] " + message) {}
};

// Error de logica del juego (ej. chocar con muro, sala no conectada, pila llena)
class InvalidActionException : public GameException {
public:
    explicit InvalidActionException(const std::string& message)
        : GameException("[Accion Invalida] " + message) {}
};

#endif // GAME_EXCEPTIONS_H