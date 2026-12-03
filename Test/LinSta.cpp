#include <iostream>
#include "models/Geometry.h"
#include "structures/LinkedStack.h"

int main(){
    LinkedStack<Point> pasos; // Pila para almacenar los pasos del jugador
    pasos.push(Point(0, 0)); // Posicion inicial
    pasos.push(Point(0, 1)); // Paso hacia arriba
    pasos.push(Point(1, 1)); // Paso hacia la derecha
    Point ultimoPaso = pasos.pop(); // Desapilamos el ultimo paso
    std::cout << "Ultimo paso: " << ultimoPaso << std::endl;
    std::cout << pasos.top() << " es el nuevo tope de la pila." << std::endl;

    int resultado = StackPuzzles::evaluatePostfix("8 2 - 3 *"); // Evaluar expresion Postfix
    std::cout << "Resultado: " << resultado << std::endl; // Deberia imprimir 18
    return 0;
}