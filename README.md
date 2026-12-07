# Pokédex Manager

This repository contains the **sixth exercise** for the Introduction to Computer Science course at **Bar-Ilan University**. The project is a C console application for managing Pokémon collections (Pokédexes) and practicing core data structures and algorithms.

## What it does

- Creates multiple named Pokédexes, each with a starter Pokémon.
- Adds, releases, evolves, and compares Pokémon in a Pokédex.
- Displays Pokémon using breadth-first, pre-order, in-order, post-order, or alphabetical traversal.
- Merges two Pokédexes and manages owners in a circular doubly linked list.
- Deletes and sorts Pokédex owners, and prints owners by traversing the circular list.

Each Pokédex is stored as a binary search tree ordered by Pokémon ID. Pokémon records are provided by the exercise implementation in `ex6.c` and `ex6.h`.

## Requirements

- A C compiler that supports C11 (for example, GCC or Clang)
- CMake 3.29 or newer, if using the CMake build

## Build and run

### With CMake

From the project directory:

```sh
cmake -S . -B build
cmake --build build
```

Run the resulting executable:

- Windows: `.\build\Debug\ex6.exe` (Visual Studio generator) or `.\build\ex6.exe` (for example, Ninja)
- Linux/macOS: `./build/ex6`

### Directly with GCC or Clang

```sh
gcc -std=c11 -Wall -Wextra -pedantic ex6.c -o ex6
```

Run `./ex6` on Linux/macOS or `.\ex6.exe` on Windows. The program is interactive; select actions from the menus and enter the requested values.

## Sample input

`input.txt` contains sample menu input for testing. To feed it to the program:

```sh
./build/ex6 < input.txt
```

On Windows, use the path to the executable produced by your selected CMake generator, for example:

```powershell
.\build\Debug\ex6.exe < input.txt
```

## Project files

- `ex6.c` — application logic and menu operations.
- `ex6.h` — data structures, Pokémon data declarations, and function prototypes.
- `CMakeLists.txt` — CMake build configuration.
- `input.txt` — sample interactive input.

This is coursework for learning purposes. Follow your course's collaboration and submission guidelines when using or sharing the code.
