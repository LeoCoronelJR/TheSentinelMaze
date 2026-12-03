#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include <iostream>
#include <string>
#include "../models/GameExceptions.h"

template <typename T>
class LinkedStack {
private:
    // Nodo interno privado (evita colision de nombres con Node<T> de List.h)
    struct StackNode {
        T data;
        StackNode* next;

        StackNode(const T& d, StackNode* n = nullptr)
            : data(d), next(n) {}
    };

    StackNode* topNode;
    int n;

    // Copia profunda manteniendo exactamente el mismo orden de tope a fondo
    void copyFrom(const LinkedStack<T>& other) {
        if (other.topNode == nullptr) {
            topNode = nullptr;
            n = 0;
            return;
        }
        topNode = new StackNode(other.topNode->data);
        StackNode* currDest = topNode;
        StackNode* currSrc = other.topNode->next;

        while (currSrc != nullptr) {
            currDest->next = new StackNode(currSrc->data);
            currDest = currDest->next;
            currSrc = currSrc->next;
        }
        n = other.n;
    }

public:
    LinkedStack() : topNode(nullptr), n(0) {}

    // 1. Destructor (Regla de los Tres)
    ~LinkedStack() {
        clear();
    }

    // 2. Constructor de copia profunda (Regla de los Tres)
    LinkedStack(const LinkedStack<T>& other) : topNode(nullptr), n(0) {
        copyFrom(other);
    }

    // 3. Operador de asignacion profunda (Regla de los Tres)
    LinkedStack<T>& operator=(const LinkedStack<T>& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    bool isEmpty() const { return topNode == nullptr; }
    bool empty() const { return isEmpty(); }
    int size() const { return n; }

    // Apilar al inicio en O(1)
    void push(const T& x) {
        StackNode* newNode = new StackNode(x, topNode);
        topNode = newNode;
        n++;
    }

    // Desapilar del inicio en O(1) con control de underflow
    T pop() {
        if (isEmpty()) {
            throw EmptyStructureException("No se puede hacer pop() en una pila vacia.");
        }
        T savedData = topNode->data;
        StackNode* aux = topNode;
        topNode = topNode->next;
        delete aux;
        n--;
        return savedData;
    }

    // Consultar el tope sin eliminarlo: O(1)
    const T& top() const {
        if (isEmpty()) {
            throw EmptyStructureException("No se puede consultar top() en una pila vacia.");
        }
        return topNode->data;
    }

    // Vaciar toda la pila liberando cada nodo en el Heap
    void clear() {
        while (topNode != nullptr) {
            StackNode* aux = topNode;
            topNode = topNode->next;
            delete aux;
        }
        n = 0;
    }

    // Imprimir de tope a fondo (util para mostrar historial de pasos)
    void print() const {
        if (isEmpty()) {
            std::cout << "  (Pila vacia)" << std::endl;
            return;
        }
        StackNode* curr = topNode;
        std::cout << "  [TOPE] ";
        while (curr != nullptr) {
            std::cout << curr->data;
            if (curr->next != nullptr) std::cout << " -> ";
            curr = curr->next;
        }
        std::cout << " [FONDO]" << std::endl;
    }
};

// Aplicaciones clasicas de Stack (Unidad 6) para los cofres con acertijos
class StackPuzzles {
private:
    static int applyOperation(int operand1, int operand2, char op) {
        switch (op) {
            case '+': return operand1 + operand2;
            case '-': return operand1 - operand2;
            case '*': return operand1 * operand2;
            case '/':
                if (operand2 == 0) {
                    throw InvalidActionException("Division por cero en expresion Postfix.");
                }
                return operand1 / operand2;
            default:
                throw InvalidActionException(std::string("Operador desconocido: ") + op);
        }
    }

public:
    // Fija 1: Verificar parentesis (), corchetes [] y llaves {} balanceados en O(N)
    static bool isBalanced(const std::string& expr) {
        LinkedStack<char> s;

        for (std::size_t i = 0; i < expr.length(); ++i) {
            char c = expr[i];

            if (c == '(' || c == '[' || c == '{') {
                s.push(c);
            } else if (c == ')' || c == ']' || c == '}') {
                if (s.isEmpty()) {
                    return false;
                }
                char topChar = s.pop();
                if ((c == ')' && topChar != '(') ||
                    (c == ']' && topChar != '[') ||
                    (c == '}' && topChar != '{')) {
                    return false;
                }
            }
            // Cualquier otro caracter (letras, numeros, espacios) se ignora
        }
        return s.isEmpty();
    }

    // Fija 2: Evaluar expresion Postfix (Reverse Polish Notation) en O(N)
    // Soporta digitos con o sin espacios, ej: "53+2*" o "6 5 2 3 + 8 * + 3 + *"
    static int evaluatePostfix(const std::string& expr) {
        LinkedStack<int> s;

        for (std::size_t i = 0; i < expr.length(); ++i) {
            char c = expr[i];

            if (c == ' ' || c == '\t') {
                continue;
            }
            if (c >= '0' && c <= '9') {
                s.push(c - '0');
            } else if (c == '+' || c == '-' || c == '*' || c == '/') {
                if (s.size() < 2) {
                    throw InvalidActionException("Expresion Postfix invalida: faltan operandos.");
                }
                int operand2 = s.pop(); // El primero que sale es el operando derecho
                int operand1 = s.pop(); // El segundo que sale es el operando izquierdo
                int result = applyOperation(operand1, operand2, c);
                s.push(result);
            } else {
                throw InvalidActionException(std::string("Caracter invalido en Postfix: ") + c);
            }
        }

        if (s.size() != 1) {
            throw InvalidActionException("Expresion Postfix mal formada: sobran operandos.");
        }
        return s.pop();
    }
};

#endif // LINKED_STACK_H