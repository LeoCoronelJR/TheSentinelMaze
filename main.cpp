#include <iostream>
#include <limits>
#include <string>

#include "models/GameExceptions.h"
#include "models/Geometry.h"
#include "models/Item.h"
#include "models/Entity.h"

#include "structures/DynamicArray.h"
#include "structures/List.h"
#include "structures/LinkedStack.h"
#include "structures/SequentialQueue.h"
#include "structures/BinarySearchTree.h"
#include "structures/HashTable.h"
#include "structures/DungeonGraph.h"

#include "algorithms/SorterSearcher.h"
#include "algorithms/BacktrackingSolver.h"

int readInt(const std::string& prompt) { // Lee un entero con validacion de entrada 
    int value;
    while (true) { // Bucle infinito hasta que se ingrese un entero valido
        std::cout << prompt; // Muestra el mensaje de solicitud
        if (std::cin >> value) { // Intenta leer un entero
            return value;
        }
        std::cin.clear(); // Limpia el estado de error del flujo
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Descarta la entrada no valida
        std::cout << "  Ingresa un numero valido." << std::endl; // Informa al usuario que la entrada no es valida
    }
}

class GameEngine {
private:
    static const int NUM_ROOMS = 6; // Numero de salas en el calabozo
    static const int MAZE_N = 6; // Dimension del laberinto (6x6) para la sala del jefe

    Player* player; // Puntero al jugador principal
    DungeonGraph dungeon; // Grafo que representa las salas y pasillos del calabozo
    HashTable<Item> encyclopedia; // Tabla hash que almacena todos los items disponibles en el juego
    BinarySearchTree<Item> bestiary; // Arbol binario de busqueda que almacena los monstruos y jefes del juego
    List<Item> inventory; // Lista que representa el inventario del jugador
    LinkedStack<Point> moveHistory; // Pila que almacena el historial de movimientos del jugador para retroceder pasos
    Rectangle roomBounds; // Rectangulo que define los limites de la sala actual para el laberinto

    int currentRoom;
    int bossRoom;
    int minElementColors;
    bool bossDefeated;

    int* roomColors;
    bool* roomCleared;
    bool* chestOpened;
    int** roomMaze;
    int** mazeSol;

    void initDungeonAndColoring() {
        dungeon.setRoomName(0, "Entrada del Calabozo");
        dungeon.setRoomName(1, "Galeria de Antorchas");
        dungeon.setRoomName(2, "Cripta Humeda");
        dungeon.setRoomName(3, "Camara del Centinela");
        dungeon.setRoomName(4, "Armeria Antigua");
        dungeon.setRoomName(5, "Santuario Sellado");

        dungeon.addEdge(0, 1);
        dungeon.addEdge(0, 2);
        dungeon.addEdge(1, 3);
        dungeon.addEdge(2, 3);
        dungeon.addEdge(3, 4);
        dungeon.addEdge(3, 5);
        dungeon.addEdge(4, 5);

        bossRoom = dungeon.getMostConnectedRoom();

        roomColors = new int[NUM_ROOMS];
        minElementColors = BacktrackingSolver::findMinColors(
            dungeon.getAdjacencyMatrix(), NUM_ROOMS, roomColors
        );

        roomCleared = new bool[NUM_ROOMS];
        chestOpened = new bool[NUM_ROOMS];
        for (int i = 0; i < NUM_ROOMS; ++i) {
            roomCleared[i] = (i == 0);
            chestOpened[i] = false;
        }
    }

    void initMazeMatrices() {
        int layout[MAZE_N][MAZE_N] = {
            {1, 1, 0, 1, 1, 1},
            {0, 1, 0, 1, 0, 1},
            {1, 1, 1, 1, 0, 0},
            {1, 0, 0, 0, 0, 1},
            {1, 1, 1, 1, 1, 1},
            {0, 0, 0, 0, 0, 1}
        };

        roomMaze = new int*[MAZE_N];
        mazeSol = new int*[MAZE_N];
        for (int r = 0; r < MAZE_N; ++r) {
            roomMaze[r] = new int[MAZE_N];
            mazeSol[r] = new int[MAZE_N];
            for (int c = 0; c < MAZE_N; ++c) {
                roomMaze[r][c] = layout[r][c];
                mazeSol[r][c] = 0;
            }
        }
    }

    void initEncyclopediaAndInventory() {
        encyclopedia.insert(Item("DAG01", "Daga Oxidada", "Arma", 15));
        encyclopedia.insert(Item("ESP01", "Espada del Centinela", "Arma", 40));
        encyclopedia.insert(Item("HAC01", "Hacha de Fuego", "Arma", 55));
        encyclopedia.insert(Item("ARC01", "Arco Elfico", "Arma", 35));
        encyclopedia.insert(Item("POC01", "Pocion Menor", "Pocion", 30));
        encyclopedia.insert(Item("POC02", "Elixir Mayor", "Pocion", 60));
        encyclopedia.insert(Item("ESC01", "Escudo de Hierro", "Armadura", 25));
        encyclopedia.insert(Item("LLA01", "Llave Maestra", "Llave", 10));
        encyclopedia.insert(Item("ANI01", "Anillo Solar", "Reliquia", 50));

        inventory.append(encyclopedia.find(Item("DAG01")));
        inventory.append(encyclopedia.find(Item("POC01")));
        inventory.append(encyclopedia.find(Item("ARC01")));
        player->equipWeapon("Daga Oxidada", 15);
    }

    void initBestiary() {
        bestiary.insert(Item("B01", "Slime de Galeria", "Monstruo", 12));
        bestiary.insert(Item("B02", "Goblin de la Cripta", "Monstruo", 18));
        bestiary.insert(Item("B03", "Esqueleto Armero", "Monstruo", 24));
        bestiary.insert(Item("B04", "Espectro del Santuario", "Monstruo", 30));
        bestiary.insert(Item("B99", "Centinela Supremo", "JEFE", 50));
    }

    void resetMazeSolution() {
        for (int r = 0; r < MAZE_N; ++r) {
            for (int c = 0; c < MAZE_N; ++c) {
                mazeSol[r][c] = 0;
            }
        }
    }

    void printHeader() const {
        std::string elem = BacktrackingSolver::getElementName(roomColors[currentRoom]);
        std::cout << "\n==================================================" << std::endl;
        std::cout << "  [" << currentRoom << "] " << dungeon.getRoomName(currentRoom)
                  << " | Zona: " << elem;
        if (currentRoom == bossRoom) std::cout << " [JEFE]";
        std::cout << std::endl;
        std::cout << "  HP: " << player->getHp() << "/" << player->getMaxHp()
                  << " | ATK: " << player->getTotalAttack()
                  << " | Arma: " << player->getEquippedWeaponName() << std::endl;
        std::cout << "==================================================" << std::endl;
    }

    void exploreRoom() {
        resetMazeSolution();
        char cmd;

        while (true) {
            Point pos = player->getPosition();
            std::cout << "\n--- " << dungeon.getRoomName(currentRoom)
                      << " | Pos: " << pos << " | Salida: (5, 5) ---" << std::endl;

            BacktrackingSolver::printMazeWithPath(
                roomMaze, mazeSol, MAZE_N, pos.gety(), pos.getx(), 5, 5
            );

            std::cout << "[w/a/s/d] Mover | [r] Retroceder | [b] Brujula | [h] Pasos | [q] Salir: ";
            std::cin >> cmd;
            if (cmd == 'q' || cmd == 'Q') break;

            try {
                if (cmd == 'r' || cmd == 'R') {
                    Point prevPos = moveHistory.pop();
                    player->setPosition(prevPos);
                    resetMazeSolution();
                    std::cout << "  Regresaste a " << prevPos << "." << std::endl;
                } else if (cmd == 'h' || cmd == 'H') {
                    std::cout << "  Historial de pasos:" << std::endl;
                    moveHistory.print();
                } else if (cmd == 'b' || cmd == 'B') {
                    bool ok = BacktrackingSolver::solveMaze(
                        roomMaze, pos.gety(), pos.getx(), 5, 5, mazeSol, MAZE_N
                    );
                    if (ok) {
                        std::cout << "  La brujula ilumina el camino con '*'." << std::endl;
                    } else {
                        std::cout << "  No hay salida desde esta casilla." << std::endl;
                    }
                } else {
                    Point dest = pos;
                    if (cmd == 'w' || cmd == 'W') dest.sety(pos.gety() - 1);
                    else if (cmd == 's' || cmd == 'S') dest.sety(pos.gety() + 1);
                    else if (cmd == 'a' || cmd == 'A') dest.setx(pos.getx() - 1);
                    else if (cmd == 'd' || cmd == 'D') dest.setx(pos.getx() + 1);
                    else throw InvalidActionException("Tecla no valida.");

                    if (roomBounds.notContain(dest)) {
                        throw InvalidActionException("Limite de la sala alcanzado.");
                    }
                    if (roomMaze[dest.gety()][dest.getx()] == 0) {
                        throw InvalidActionException("Un muro bloquea el paso.");
                    }

                    moveHistory.push(pos);
                    player->setPosition(dest);
                    resetMazeSolution();

                    if (dest == Point(5, 5)) {
                        std::cout << "  Llegaste a la puerta de salida!" << std::endl;
                    }
                }
            } catch (const GameException& e) {
                std::cout << "  [!] " << e.what() << std::endl;
            }
        }
    }

    void travelToRoom() {
        std::cout << "\n--- VIAJAR ---" << std::endl;   
        dungeon.printNeighbors(currentRoom);

        int dest = readInt("Sala destino (-1 cancelar): ");
        if (dest == -1) return;

        if (!dungeon.hasEdge(currentRoom, dest)) {
            throw InvalidActionException("No hay pasillo directo a la sala " + std::to_string(dest) + ".");
        }

        currentRoom = dest;
        player->setPosition(Point(0, 0));
        moveHistory.clear();
        resetMazeSolution();
        std::cout << "  Entraste a " << dungeon.getRoomName(currentRoom) << "." << std::endl;
    }

    void runCombat() {
        std::cout << "\n--- COMBATE ---" << std::endl;
        if (roomCleared[currentRoom]) {
            std::cout << "  No quedan enemigos en esta sala." << std::endl;
            return;
        }

        std::string elem = BacktrackingSolver::getElementName(roomColors[currentRoom]);
        DynamicArray<Entity*> enemies(4);
        int bestiaryPowerKey = 0;

        if (currentRoom == bossRoom) {
            enemies.pushBack(EntityFactory::createEnemy("boss", "Centinela Supremo", 110, 16, elem));
            bestiaryPowerKey = 50;
        } else if (currentRoom == 1) {
            enemies.pushBack(EntityFactory::createEnemy("monster", "Slime de Galeria", 40, 8, elem));
            enemies.pushBack(EntityFactory::createEnemy("monster", "Goblin Vigilante", 35, 9, elem));
            bestiaryPowerKey = 12;
        } else if (currentRoom == 2) {
            enemies.pushBack(EntityFactory::createEnemy("monster", "Goblin de la Cripta", 55, 11, elem));
            bestiaryPowerKey = 18;
        } else if (currentRoom == 4) {
            enemies.pushBack(EntityFactory::createEnemy("monster", "Esqueleto Armero", 65, 13, elem));
            bestiaryPowerKey = 24;
        } else {
            enemies.pushBack(EntityFactory::createEnemy("monster", "Espectro del Santuario", 75, 15, elem));
            bestiaryPowerKey = 30;
        }

        SequentialQueue<Entity*> turnQueue(10);
        turnQueue.enqueue(player);
        for (int i = 0; i < enemies.size(); ++i) {
            turnQueue.enqueue(enemies[i]);
            std::cout << "  * ";
            enemies[i]->printStatus();
        }

        bool fled = false;
        int round = 1;

        while (player->isAlive() && !fled) {
            Entity* aliveTarget = nullptr;
            for (int i = 0; i < enemies.size(); ++i) {
                if (enemies[i]->isAlive()) {
                    aliveTarget = enemies[i];
                    break;
                }
            }
            if (aliveTarget == nullptr) break;

            Entity* currentTurn = turnQueue.dequeue();
            if (!currentTurn->isAlive()) continue;

            std::cout << "\n[Turno " << round++ << "] " << currentTurn->getName() << ":" << std::endl;

            if (currentTurn == player) {
                int action = readInt("  1. Atacar | 2. Curar (+30 HP) | 3. Huir: ");
                if (action == 1) {
                    player->executeTurn(aliveTarget);
                } else if (action == 2) {
                    player->heal(30);
                    std::cout << "  HP actual: " << player->getHp()
                              << "/" << player->getMaxHp() << std::endl;
                } else {
                    std::cout << "  Escapaste del combate." << std::endl;
                    fled = true;
                }
            } else {
                currentTurn->executeTurn(player);
            }

            if (currentTurn->isAlive() && !fled) {
                turnQueue.enqueue(currentTurn);
            }
        }

        if (!fled && player->isAlive()) {
            roomCleared[currentRoom] = true;
            bestiary.remove(Item::makePowerKey(bestiaryPowerKey));
            std::cout << "\n  Victoria! Sala despejada." << std::endl;

            if (currentRoom == bossRoom) {
                bossDefeated = true;
                std::cout << "  HAS VENCIDO AL CENTINELA SUPREMO!" << std::endl;
            } else {
                Item reward = encyclopedia.find(Item("POC01"));
                inventory.append(reward);
                std::cout << "  Obtuviste: " << reward << std::endl;
            }
        } else if (!player->isAlive()) {
            std::cout << "\n  Has caido en combate..." << std::endl;
        }

        for (int i = 0; i < enemies.size(); ++i) {
            delete enemies[i];
        }
    }

    void openPuzzleChest() {
        std::cout << "\n--- COFRE SELLADO ---" << std::endl;
        if (chestOpened[currentRoom]) {
            std::cout << "  Este cofre ya fue abierto." << std::endl;
            return;
        }

        std::cout << "  1. Sello de simbolos (balancea (), [] y {})\n"
                  << "  2. Sello numerico (expresion postfija que de 16, ej: 5 3 + 2 *)\n"
                  << "  0. Volver" << std::endl;
        int opt = readInt("  Elige: ");
        if (opt == 0) return;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        bool unlocked = false;

        if (opt == 1) {
            std::string expr;
            std::cout << "  Expresion: ";
            std::getline(std::cin, expr);
            if (!expr.empty() && StackPuzzles::isBalanced(expr)) {
                unlocked = true;
            } else {
                std::cout << "  El sello rechaza esa combinacion." << std::endl;
            }
        } else if (opt == 2) {
            std::string expr;
            std::cout << "  Expresion: ";
            std::getline(std::cin, expr);
            int val = StackPuzzles::evaluatePostfix(expr);
            std::cout << "  Resultado: " << val << std::endl;
            if (val == 16) {
                unlocked = true;
            } else {
                std::cout << "  Debe dar 16 para abrirse." << std::endl;
            }
        } else {
            throw InvalidActionException("Opcion no valida.");
        }

        if (unlocked) {
            List<Item> chestLoot;
            if (currentRoom % 2 == 0) {
                chestLoot.append(encyclopedia.find(Item("ESP01")));
                chestLoot.append(encyclopedia.find(Item("POC02")));
            } else {
                chestLoot.append(encyclopedia.find(Item("HAC01")));
                chestLoot.append(encyclopedia.find(Item("ANI01")));
            }

            std::cout << "  Sello roto! Recibes:" << std::endl;
            chestLoot.print();

            inventory.combine(chestLoot);
            chestOpened[currentRoom] = true;
        }
    }

    void manageInventory() {
        while (true) {
            std::cout << "\n--- MOCHILA ---" << std::endl;
            inventory.print();
            std::cout << "\n  1. Equipar / Usar (por codigo)" << std::endl;
            std::cout << "  2. Intercambiar primeros 2 objetos" << std::endl;
            std::cout << "  3. Ordenar por poder" << std::endl;
            std::cout << "  4. Buscar por poder" << std::endl;
            std::cout << "  5. Resumen ordenado y busqueda rapida" << std::endl;
            std::cout << "  0. Volver" << std::endl;

            int opt = readInt("  Elige: ");
            if (opt == 0) break;

            try {
                if (opt == 1) {
                    std::string code;
                    std::cout << "  Codigo (ej. ESP01, POC01): ";
                    std::cin >> code;
                    Node<Item>* node = inventory.search(Item(code));
                    if (node == nullptr) {
                        throw InvalidActionException("No tienes el objeto " + code + ".");
                    }
                    if (node->data.getType() == "Arma") {
                        player->equipWeapon(node->data.getName(), node->data.getPower());
                        std::cout << "  Equipaste: " << node->data << std::endl;
                    } else if (node->data.getType() == "Pocion") {
                        player->heal(node->data.getPower());
                        std::cout << "  Curado! HP: " << player->getHp()
                                  << "/" << player->getMaxHp() << std::endl;
                        inventory.delete_node(node);
                    } else {
                        std::cout << "  Objeto: " << node->data << std::endl;
                    }
                } else if (opt == 2) {
                    inventory.swapAdjacent(inventory.nil->next);
                    std::cout << "  Orden actualizado." << std::endl;
                } else if (opt == 3) {
                    SorterSearcher::bubbleSortLinked(inventory);
                    std::cout << "  Mochila ordenada por poder." << std::endl;
                } else if (opt == 4) {
                    SorterSearcher::bubbleSortLinked(inventory);
                    int power = readInt("  Poder a buscar: ");
                    Node<Item>* found = SorterSearcher::binarySearchLinked(
                        inventory, Item::makePowerKey(power)
                    );
                    if (found != nullptr) {
                        std::cout << "  Encontrado: " << found->data << std::endl;
                    } else {
                        std::cout << "  No tienes ningun objeto con poder " << power << "." << std::endl;
                    }
                } else if (opt == 5) {
                    DynamicArray<Item> seqBag(inventory.size() > 0 ? inventory.size() : 4);
                    Node<Item>* curr = inventory.nil->next;
                    while (curr != inventory.nil) {
                        seqBag.pushBack(curr->data);
                        curr = curr->next;
                    }

                    SorterSearcher::bubbleSortSequential(seqBag);
                    seqBag.print();

                    int power = readInt("  Buscar poder (-1 salir): ");
                    if (power != -1) {
                        int idx = SorterSearcher::binarySearchSequential(
                            seqBag, Item::makePowerKey(power)
                        );
                        if (idx != -1) {
                            std::cout << "  Encontrado en posicion [" << idx << "]: " << seqBag[idx] << std::endl;
                        } else {
                            std::cout << "  No encontrado." << std::endl;
                        }
                    }
                } else {
                    throw InvalidActionException("Opcion no valida.");
                }
            } catch (const GameException& e) {
                std::cout << "  [!] " << e.what() << std::endl;
            }
        }
    }

    void consultEncyclopedia() {
        std::cout << "\n--- ENCICLOPEDIA DE OBJETOS ---" << std::endl;
        int opt = readInt("  1. Ver catalogo completo | 2. Buscar por codigo | 0. Volver: ");

        if (opt == 1) {
            encyclopedia.printTable();
        } else if (opt == 2) {
            std::string code;
            std::cout << "  Codigo (ej. ESP01, HAC01, POC02): ";
            std::cin >> code;
            const Item& found = encyclopedia.find(Item(code));
            std::cout << "  " << found << std::endl;
        }
    }

    void consultBestiary() {
        std::cout << "\n--- BESTIARIO ---" << std::endl;
        bestiary.printTree();

        if (!bestiary.isEmpty()) {
            std::cout << "\n  Mas debil:  " << bestiary.findMin() << std::endl;
            std::cout << "  Mas fuerte: " << bestiary.findMax() << std::endl;

            int power = readInt("  Verificar nivel de amenaza (-1 volver): ");
            if (power != -1) {
                bool exists = bestiary.contains(Item::makePowerKey(power));
                std::cout << "  Amenaza de poder " << power << ": "
                          << (exists ? "ACTIVA" : "No registrada") << std::endl;
            }
        }
    }

    void showDungeonMapAndColoring() const {
        std::cout << "\n--- MAPA DEL CALABOZO ---" << std::endl;
        dungeon.printMatrix();
        std::cout << std::endl;
        dungeon.printAdjacencyLists();

        std::cout << "\n  Camara del Jefe: [" << bossRoom << "] "
                  << dungeon.getRoomName(bossRoom) << std::endl;

        std::cout << "  Zonas elementales (" << minElementColors << " elementos activos):" << std::endl;
        for (int i = 0; i < NUM_ROOMS; ++i) {
            std::cout << "   - [" << i << "] " << dungeon.getRoomName(i)
                      << " -> " << BacktrackingSolver::getElementName(roomColors[i]) << std::endl;
        }
    }

public:
    GameEngine()
        : player(new Player("Centinela", 120, 15, Point(0, 0))),
          dungeon(NUM_ROOMS),
          encyclopedia(7),
          roomBounds(Point(0, 0), Point(MAZE_N - 1, MAZE_N - 1)),
          currentRoom(0),
          bossRoom(0),
          minElementColors(0),
          bossDefeated(false),
          roomColors(nullptr),
          roomCleared(nullptr),
          chestOpened(nullptr),
          roomMaze(nullptr),
          mazeSol(nullptr) {
        initDungeonAndColoring();
        initMazeMatrices();
        initEncyclopediaAndInventory();
        initBestiary();
    }

    GameEngine(const GameEngine&) = delete;
    GameEngine& operator=(const GameEngine&) = delete;

    ~GameEngine() {
        delete player;
        delete[] roomColors;
        delete[] roomCleared;
        delete[] chestOpened;

        if (roomMaze != nullptr) {
            for (int r = 0; r < MAZE_N; ++r) delete[] roomMaze[r];
            delete[] roomMaze;
        }
        if (mazeSol != nullptr) {
            for (int r = 0; r < MAZE_N; ++r) delete[] mazeSol[r];
            delete[] mazeSol;
        }
    }

    void run() {
        std::cout << "\n==================================================" << std::endl;
        std::cout << "               THE SENTINEL'S MAZE" << std::endl;
        std::cout << "  Objetivo: Vence al Jefe en [" << bossRoom << "] "
                  << dungeon.getRoomName(bossRoom) << std::endl;
        std::cout << "==================================================" << std::endl;

        while (player->isAlive() && !bossDefeated) {
            printHeader();
            std::cout << "  1. Explorar sala" << std::endl;
            std::cout << "  2. Viajar a otra sala" << std::endl;
            std::cout << "  3. Combatir" << (roomCleared[currentRoom] ? " (Despejada)" : " [!]") << std::endl;
            std::cout << "  4. Abrir cofre" << (chestOpened[currentRoom] ? " (Abierto)" : " [*]") << std::endl;
            std::cout << "  5. Mochila" << std::endl;
            std::cout << "  6. Enciclopedia" << std::endl;
            std::cout << "  7. Bestiario" << std::endl;
            std::cout << "  8. Mapa del Calabozo" << std::endl;
            std::cout << "  0. Salir" << std::endl;

            int option = readInt("\nOpcion: ");
            if (option == 0) {
                std::cout << "Hasta pronto!" << std::endl;
                break;
            }

            try {
                switch (option) {
                    case 1: exploreRoom(); break;
                    case 2: travelToRoom(); break;
                    case 3: runCombat(); break;
                    case 4: openPuzzleChest(); break;
                    case 5: manageInventory(); break;
                    case 6: consultEncyclopedia(); break;
                    case 7: consultBestiary(); break;
                    case 8: showDungeonMapAndColoring(); break;
                    default:
                        throw InvalidActionException("Elige una opcion del 0 al 8.");
                }
            } catch (const GameException& e) {
                std::cout << "  [!] " << e.what() << std::endl;
            }
        }

        if (bossDefeated) {
            std::cout << "\nFelicidades! Completaste The Sentinel's Maze." << std::endl;
        }
    }
};

int main() {
    GameEngine game;
    game.run();
    return 0;
}