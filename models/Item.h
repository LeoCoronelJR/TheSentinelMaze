#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>

class Item {
private:
    std::string code; // Clave unica para HashTable (ej. "ESP01", "POC02")
    std::string name; // Nombre visible (ej. "Espada de Fuego")
    std::string type; // Categoria (ej. "Arma", "Pocion", "Llave")
    int power;        // Poder de ataque o curacion (criterio para Sort/Search)

public:
    // Constructor flexible: sirve como Item(), Item("ESP01") o completo
    Item(const std::string& c = "",
         const std::string& n = "Desconocido",
         const std::string& t = "Comun",
         int p = 0)
        : code(c), name(n), type(t), power(p) {}

    // Accessors
    std::string getCode() const { return code; }
    std::string getName() const { return name; }
    std::string getType() const { return type; }
    int getPower() const { return power; }

    // Mutators
    void setPower(int p) { power = p; }

    // Metodo auxiliar para crear un Item temporal solo con poder (para Binary Search)
    static Item makePowerKey(int targetPower) {
        return Item("", "", "", targetPower);
    }

    // Igualdad por codigo unico (usado en HashTable y busqueda exacta en List)
    bool operator==(const Item& other) const {
        return code == other.code;
    }

    bool operator!=(const Item& other) const {
        return !(*this == other);
    }

    // Orden por poder (usado en Bubble Sort y Binary Search)
    bool operator<(const Item& other) const {
        return power < other.power;
    }

    bool operator>(const Item& other) const {
        return power > other.power;
    }

    // Impresion limpia en consola
    friend std::ostream& operator<<(std::ostream& os, const Item& item) {
        os << "[" << item.code << "] " << item.name
           << " (" << item.type << " | Poder: " << item.power << ")";
        return os;
    }
};

#endif // ITEM_H