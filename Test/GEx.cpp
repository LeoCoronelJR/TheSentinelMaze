#include <iostream>
#include "models/GameExceptions.h"

void usarPocion(int cantidadPociones){
    if (cantidadPociones <= 0) {
        throw EmptyStructureException("No hay pociones disponibles para usar.");
    }
    std::cout << "Te curaste +20 HP!" << std::endl;
}

int calcularGolpe(int ataque, int defensa) {
    if (defensa <= 0){
        throw InvalidActionException("Division por cero.");
    }
    return ataque / defensa;
}
int main(){
    int e = 0;
    int sala;
    try {
        usarPocion(0);
        std::cout << "Cantidad de pociones (antes de usar): " << e << std::endl;
        std::cout << "Te quedan " << e - 1 << " pociones." << std::endl;
    } catch (const EmptyStructureException& e) {
        std::cout << "Ups: " << e.what() << std::endl;
    }

    try {
        int golpe = calcularGolpe(10, 0);
        std::cout << "Golpe calculado: " << golpe << std::endl;
    } catch (const InvalidActionException& e) {
        std::cout << "Ups: " << e.what() << std::endl;
    }
    
    while (true){
        std::cout << "Ingresa numero de sala: ";
        std::cin >> sala;
        try {
            if (sala < 0 || sala > 5){
                throw IndexOutOfBoundsException("Sala no valida (Usa 0 o 5).");  
            }
            std::cout << "Sala seleccionada: " << sala << ", entrando... " << std::endl;
            break;
        } catch (const IndexOutOfBoundsException& e) {
            std::cout << "Ups: " << e.what() << "Intenta de nuevo." << std::endl;
        }
    }
    std::cout << "Programa finalizado." << std::endl;
    return 0;
}