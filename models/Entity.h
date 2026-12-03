#ifndef ENTITY_H
#define ENTITY_H

#include <iostream>
#include <string>
#include "Geometry.h"
#include "GameExceptions.h"

// Clase base ABSTRACTA (no se puede instanciar directamente por tener metodos virtuales puros = 0)
class Entity {
protected:
    std::string name;
    int hp;
    int maxHp;
    int baseAttack;
    Point position;

public:
    Entity(const std::string& n, int health, int atk, const Point& pos = Point(0, 0))
        : name(n),
          hp(health > 0 ? health : 1),
          maxHp(health > 0 ? health : 1),
          baseAttack(atk > 0 ? atk : 1),
          position(pos) {}

    // Destructor virtual obligatorio para liberar clases hijas mediante punteros Entity*
    virtual ~Entity() {}

    // Accessors
    std::string getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getBaseAttack() const { return baseAttack; }
    Point getPosition() const { return position; }
    bool isAlive() const { return hp > 0; }

    // Mutators
    void setPosition(const Point& pos) { position = pos; }

    void takeDamage(int damage) {
        if (damage < 0) return;
        hp -= damage;
        if (hp < 0) hp = 0;
    }

    void heal(int amount) {
        if (amount <= 0) return;
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }

    // Metodos virtuales puros (obligan a cada subclase a definir su propio comportamiento)
    virtual void executeTurn(Entity* target) = 0;
    virtual std::string getRole() const = 0;

    virtual void printStatus() const {
        std::cout << "[" << getRole() << "] " << name
                  << " | HP: " << hp << "/" << maxHp
                  << " | ATK base: " << baseAttack;
    }
};

// Clase derivada 1: Jugador
class Player : public Entity {
private:
    int weaponBonus;
    std::string equippedWeaponName;

public:
    Player(const std::string& n = "Centinela", int health = 120, int atk = 15,
           const Point& pos = Point(0, 0))
        : Entity(n, health, atk, pos),
          weaponBonus(0),
          equippedWeaponName("Punos") {}

    void equipWeapon(const std::string& wName, int bonus) {
        equippedWeaponName = wName;
        weaponBonus = bonus > 0 ? bonus : 0;
    }

    int getWeaponBonus() const { return weaponBonus; }
    std::string getEquippedWeaponName() const { return equippedWeaponName; }
    int getTotalAttack() const { return baseAttack + weaponBonus; }

    std::string getRole() const override {
        return "Jugador";
    }

    void executeTurn(Entity* target) override {
        if (target == nullptr) {
            throw InvalidActionException("Objetivo nulo en turno del Jugador.");
        }
        if (!isAlive() || !target->isAlive()) return;

        int dmg = getTotalAttack();
        target->takeDamage(dmg);
        std::cout << "  >> " << name << " ataca con [" << equippedWeaponName
                  << "] a " << target->getName() << " por " << dmg << " de danio! "
                  << "(HP enemigo: " << target->getHp() << "/" << target->getMaxHp() << ")"
                  << std::endl;
    }

    void printStatus() const override {
        Entity::printStatus();
        std::cout << " | Arma: " << equippedWeaponName << " (+" << weaponBonus << ")"
                  << " | Pos: " << position << std::endl;
    }
};

// Clase derivada 2: Monstruo comun
class Monster : public Entity {
private:
    std::string element;

public:
    Monster(const std::string& n, int health, int atk,
            const std::string& elem = "Neutro", const Point& pos = Point(2, 2))
        : Entity(n, health, atk, pos), element(elem) {}

    std::string getElement() const { return element; }

    std::string getRole() const override {
        return "Monstruo";
    }

    void executeTurn(Entity* target) override {
        if (target == nullptr) {
            throw InvalidActionException("Objetivo nulo en turno del Monstruo.");
        }
        if (!isAlive() || !target->isAlive()) return;

        target->takeDamage(baseAttack);
        std::cout << "  << " << name << " (" << element << ") golpea a "
                  << target->getName() << " por " << baseAttack << " de danio! "
                  << "(Tu HP: " << target->getHp() << "/" << target->getMaxHp() << ")"
                  << std::endl;
    }

    void printStatus() const override {
        Entity::printStatus();
        std::cout << " | Elemento: " << element << std::endl;
    }
};

// Clase derivada 3: Jefe (cada 2 turnos ejecuta un golpe critico especial)
class Boss : public Entity {
private:
    std::string element;
    int turnCount;

public:
    Boss(const std::string& n, int health, int atk,
         const std::string& elem = "Oscuridad", const Point& pos = Point(4, 4))
        : Entity(n, health, atk, pos), element(elem), turnCount(0) {}

    std::string getElement() const { return element; }

    std::string getRole() const override {
        return "JEFE";
    }

    void executeTurn(Entity* target) override {
        if (target == nullptr) {
            throw InvalidActionException("Objetivo nulo en turno del Jefe.");
        }
        if (!isAlive() || !target->isAlive()) return;

        turnCount++;
        bool isSpecial = (turnCount % 2 == 0);
        int dmg = isSpecial ? (baseAttack + 12) : baseAttack;

        target->takeDamage(dmg);
        if (isSpecial) {
            std::cout << "  !! [GOLPE CRITICO] " << name << " desata furia de "
                      << element << " contra " << target->getName()
                      << " por " << dmg << " de danio! ";
        } else {
            std::cout << "  << " << name << " embiste a " << target->getName()
                      << " por " << dmg << " de danio! ";
        }
        std::cout << "(Tu HP: " << target->getHp() << "/" << target->getMaxHp() << ")"
                  << std::endl;
    }

    void printStatus() const override {
        Entity::printStatus();
        std::cout << " | Elemento: " << element << " (Critico cada 2 turnos)" << std::endl;
    }
};

// Patron de diseno FACTORY: centraliza la creacion dinamica de enemigos polimorficos
class EntityFactory {
public:
    static Entity* createEnemy(const std::string& type,
                               const std::string& name,
                               int hp,
                               int atk,
                               const std::string& element = "Neutro") {
        if (type == "monster") {
            return new Monster(name, hp, atk, element);
        } else if (type == "boss") {
            return new Boss(name, hp, atk, element);
        }
        throw InvalidActionException("Tipo de entidad desconocido en EntityFactory: " + type);
    }
};

#endif // ENTITY_H