#include <iostream>
#include "models/Geometry.h"
#include "models/Item.h"
#include "structures/DynamicArray.h"


int main() {
    DynamicArray<int> puntajes(2); // Capacidad inicial de 2 para probar el redimensionamiento
    puntajes.pushBack(40); // Agrega un puntaje
    puntajes.pushBack(15); // Agrega otro puntaje, esto debería llenar la capacidad inicial
    puntajes.pushBack(80); // Esto debería duplicar la capacidad del arreglo dinámico
    puntajes.pushBack(5); // Agrega otro puntaje
    std::cout << puntajes.size() << " puntajes guardados." << std::endl;
    std::cout << "Capacidad actual: " << puntajes.getCapacity() << std::endl;
    int minPuntaje = puntajes[0]; // Inicializamos el puntaje mínimo con el primer elemento
    for (int i = 0; i < puntajes.size(); ++i) { // Iteramos sobre todos los puntajes
        std::cout << "Puntaje " << i << ": " << puntajes[i] << std::endl;
        if (puntajes[i] < minPuntaje) { // Comparamos para encontrar el puntaje mínimo
            minPuntaje = puntajes[i];
        }
    }
    std::cout << "Puntaje minimo: " << minPuntaje << std::endl;
    return 0;
}