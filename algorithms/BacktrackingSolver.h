#ifndef BACKTRACKING_SOLVER_H
#define BACKTRACKING_SOLVER_H

#include <iostream>
#include <string>

class BacktrackingSolver {
private:
    // Verifica si es legal asignar 'color' al vertice 'v' (ningun vecino lo tiene)
    static bool isSafeColor(bool** adjMatrix, int numVertices, const int* colors, int v, int color) {
        for (int i = 0; i < numVertices; ++i) {
            if (adjMatrix[v][i] && colors[i] == color) {
                return false;
            }
        }
        return true;
    }

    // Backtracking recursivo para coloreo de grafos
    static bool colorGraphUtil(bool** adjMatrix, int numVertices, int m, int* colors, int v) {
        // Caso base: todos los vertices tienen color asignado
        if (v == numVertices) {
            return true;
        }

        // Probar colores del 1 al m
        for (int c = 1; c <= m; ++c) {
            if (isSafeColor(adjMatrix, numVertices, colors, v, c)) {
                colors[v] = c; // Asignacion tentativa

                if (colorGraphUtil(adjMatrix, numVertices, m, colors, v + 1)) {
                    return true;
                }

                // Backtrack: deshacer asignacion si el camino fallo
                colors[v] = 0;
            }
        }
        return false;
    }

    // Verifica si la celda (row, col) es transitable dentro del laberinto N x N
    static bool isSafeMaze(int** maze, int** sol, bool** visited, int row, int col, int N) {
        return (row >= 0 && row < N &&
                col >= 0 && col < N &&
                maze[row][col] == 1 &&
                sol[row][col] == 0 &&
                !visited[row][col]);
    }

    // Backtracking recursivo para Rat in the Maze (4 direcciones: Abajo, Derecha, Arriba, Izquierda)
    static bool solveMazeUtil(int** maze, int row, int col,
                              int endRow, int endCol,
                              int** sol, bool** visited, int N) {
        // Caso base: llegamos a la salida
        if (row == endRow && col == endCol && maze[row][col] == 1) {
            sol[row][col] = 1;
            return true;
        }

        if (isSafeMaze(maze, sol, visited, row, col, N)) {
            sol[row][col] = 1;
            visited[row][col] = true;

            // Intentar avanzar en las 4 direcciones
            if (solveMazeUtil(maze, row + 1, col, endRow, endCol, sol, visited, N)) return true; // Abajo
            if (solveMazeUtil(maze, row, col + 1, endRow, endCol, sol, visited, N)) return true; // Derecha
            if (solveMazeUtil(maze, row - 1, col, endRow, endCol, sol, visited, N)) return true; // Arriba
            if (solveMazeUtil(maze, row, col - 1, endRow, endCol, sol, visited, N)) return true; // Izquierda

            // Backtrack: esta celda lleva a un callejon sin salida
            sol[row][col] = 0;
            return false;
        }
        return false;
    }

public:
    // 1A. Colorea un grafo con exactamente 'm' colores disponibles
    static bool colorGraph(bool** adjMatrix, int numVertices, int m, int* colors) {
        if (adjMatrix == nullptr || colors == nullptr || numVertices <= 0 || m <= 0) {
            return false;
        }
        for (int i = 0; i < numVertices; ++i) {
            colors[i] = 0;
        }
        return colorGraphUtil(adjMatrix, numVertices, m, colors, 0);
    }

    // 1B. Encuentra el numero MINIMO de colores (numero cromatico) para colorear el grafo
    static int findMinColors(bool** adjMatrix, int numVertices, int* colors) {
        for (int m = 1; m <= numVertices; ++m) {
            if (colorGraph(adjMatrix, numVertices, m, colors)) {
                return m;
            }
        }
        return -1;
    }

    // Traduce el ID de color a una faccion elemental del calabozo
    static std::string getElementName(int colorId) {
        switch (colorId) {
            case 1: return "Fuego";
            case 2: return "Hielo";
            case 3: return "Veneno";
            case 4: return "Oscuridad";
            case 5: return "Rayo";
            case 6: return "Arcano";
            default: return "Sin Elemento";
        }
    }

    // 2. Resuelve Rat in the Maze desde (startRow, startCol) hasta (endRow, endCol)
    static bool solveMaze(int** maze, int startRow, int startCol,
                          int endRow, int endCol, int** sol, int N) {
        if (maze == nullptr || sol == nullptr || N <= 0) {
            return false;
        }
        if (startRow < 0 || startRow >= N || startCol < 0 || startCol >= N ||
            endRow < 0 || endRow >= N || endCol < 0 || endCol >= N) {
            return false;
        }

        // Inicializar matriz solucion en 0 y reservar matriz auxiliar de visitados
        bool** visited = new bool*[N];
        for (int i = 0; i < N; ++i) {
            visited[i] = new bool[N];
            for (int j = 0; j < N; ++j) {
                sol[i][j] = 0;
                visited[i][j] = false;
            }
        }

        bool found = solveMazeUtil(maze, startRow, startCol, endRow, endCol, sol, visited, N);

        // Liberar memoria dinamica de visited (cero fugas)
        for (int i = 0; i < N; ++i) {
            delete[] visited[i];
        }
        delete[] visited;

        return found;
    }

    // Dibuja el laberinto en ASCII mostrando la ruta calculada por la Brujula Magica
    static void printMazeWithPath(int** maze, int** sol, int N,
                                  int startRow, int startCol,
                                  int endRow, int endCol) {
        std::cout << "  Leyenda: @ Inicio | E Salida | * Ruta | # Muro | . Libre" << std::endl;
        for (int r = 0; r < N; ++r) {
            std::cout << "  ";
            for (int c = 0; c < N; ++c) {
                if (r == startRow && c == startCol) {
                    std::cout << "@ ";
                } else if (r == endRow && c == endCol) {
                    std::cout << "E ";
                } else if (maze[r][c] == 0) {
                    std::cout << "# ";
                } else if (sol != nullptr && sol[r][c] == 1) {
                    std::cout << "* ";
                } else {
                    std::cout << ". ";
                }
            }
            std::cout << std::endl;
        }
    }
};

#endif // BACKTRACKING_SOLVER_H