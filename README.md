# The Sentinel's Maze

A console-based dungeon crawler written in C++17 for the **Advanced Programming** course.

## Overview
Explore a 6-room dungeon, navigate mazes, solve stack-based puzzles to unlock chests, equip stronger weapons, and defeat enemies in turn-based combat until reaching the Final Boss.

All data structures and algorithms are implemented from scratch with generic templates and manual dynamic memory management (no prohibited STL containers).

## Project Structure
* `main.cpp` — Core `GameEngine`, interactive console menu, and memory cleanup.
* `models/` — `GameExceptions.h`, `Geometry.h`, `Item.h`, `Entity.h` (abstract base class, polymorphism, and `EntityFactory`).
* `structures/` — `DynamicArray.h`, `List.h` (circular doubly linked with sentinel `nil`), `LinkedStack.h`, `SequentialQueue.h`, `BinarySearchTree.h`, `HashTable.h`, `DungeonGraph.h`.
* `algorithms/` — `SorterSearcher.h` (sequential & linked Bubble Sort / Binary Search) and `BacktrackingSolver.h` (Graph Coloring & Rat in the Maze).

## Compile & Run
```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o sentinel_maze
./sentinel_maze
```