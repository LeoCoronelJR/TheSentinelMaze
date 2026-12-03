#include <iostream>
#include "models/GameExceptions.h"
#include "models/Item.h"
#include "models/Geometry.h"

Point calcularDestino(const Point& actual, char mov, const Rectangle& mapa) {
    Point destino = actual; // Copiamos la posicion actual y solo tocamos 1 eje

    switch (mov) { // w=arriba, s=abajo, a=izquierda, d=derecha
        case 'w': destino.sety(actual.gety() + 1); break;
        case 's': destino.sety(actual.gety() - 1); break;
        case 'a': destino.setx(actual.getx() - 1); break;
        case 'd': destino.setx(actual.getx() + 1); break;
        default:  throw InvalidActionException("Tecla invalida (usa w, a, s, d o q)."); // Cualquier otra tecla es invalida
    }

    if (mapa.notContain(destino)) {
        throw InvalidActionException("Chocaste con el muro del mapa!");
    }
    return destino;
}

int main(){
    Rectangle mapa(Point(0, 0), Point(5, 5));
    Point jugador(2, 2);
    char mov;

    while (true) {
            std::cout << "Posicion: " << jugador << " | Mover (w/a/s/d, q salir): ";
            std::cin >> mov;
            if (mov == 'q') break; // Salir del bucle si el jugador presiona 'q'

            try {
                jugador = calcularDestino(jugador, mov, mapa); // Actualizamos la posicion del jugador si el movimiento es valido
            } catch (const GameException& e) {
                std::cout << "Ups: " << e.what() << std::endl;
            }
        }

    return 0;
}