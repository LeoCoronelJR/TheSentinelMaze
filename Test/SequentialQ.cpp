#include <iostream>
#include <string>
#include "structures/SequentialQueue.h"

int main() {
    try {
        SequentialQueue<std::string> combate(3);
        combate.enqueue("Jugador");
        combate.enqueue("Goblin");
        combate.enqueue("Esqueleto");

        for (int i = 0; i < 2; ++i) {
            std::string turno = combate.dequeue();
            std::cout << "Ataca: " << turno << std::endl;
            combate.enqueue(turno);
        }

        std::cout << "head=" << combate.getHead()
                  << " | tail=" << combate.getTail() << std::endl;
        combate.print();
    } catch (const GameException& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    return 0;
}