#include <iostream>
#include <string>
#include "structures/SequentialQueue.h"

int main() {
    try {
        SequentialQueue<std::string> combate(3); // Capacidad de 3 para simular un combate con 3 participantes
        combate.enqueue("Jugador"); // Encola al jugador
        combate.enqueue("Goblin"); // Encola al enemigo
        combate.enqueue("Esqueleto"); // Encola al enemigo

        for (int i = 0; i < 2; ++i) { // Simula 2 rondas de combate
            std::string turno = combate.dequeue(); // Saca al participante del frente de la cola
            std::cout << "Ataca: " << turno << std::endl;
            combate.enqueue(turno); // Vuelve a encolar al participante al final de la cola
        }

        std::cout << "head=" << combate.getHead()
                  << " | tail=" << combate.getTail() << std::endl;
        combate.print(); // Muestra el estado actual de la cola
    } catch (const GameException& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    return 0;
}