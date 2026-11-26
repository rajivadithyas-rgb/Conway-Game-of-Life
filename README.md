# Conway's Game of Life

A terminal-based implementation of Conway's Game of Life written in C++17, using `ncurses` for an interactive interface.

The project simulates cellular automaton behavior on a two-dimensional grid, with support for interactive cell editing, generation history, and cycle detection.

## Features

- **Interactive grid:** Create custom initial configurations by toggling individual cells.
- **Conway's Game of Life:** Implements the standard rules of cell survival, death, and reproduction.
- **Toroidal boundaries:** The grid wraps around at its edges, allowing cells to interact across opposite boundaries.
- **Simulation controls:** Pause, resume, advance, and rewind the simulation.
- **Generation history:** Stores previous grid states, allowing the simulation to move backward through generations.
- **Cycle detection:** Detects repeated grid configurations and reports the cycle length.
- **Terminal interface:** Uses `ncurses` for grid rendering, cursor movement, and keyboard input.

## Requirements

- C++ compiler supporting C++17
- GNU Make
- `ncurses` development library

On Ubuntu or Debian-based Linux distributions, install the dependencies using:

```bash
sudo apt update
sudo apt install build-essential libncurses-dev
```

## Project Structure

```text
game-of-life/
├── include/
│   ├── mech.hpp
│   └── term.hpp
├── src/
│   ├── main.cpp
│   ├── mech.cpp
│   └── term.cpp
├── Makefile
└── README.md
```

## Build and Run

Clone the repository:

```bash
git clone <repository-url>
cd Conway-Game-Of-Life
```

Compile the project:

```bash
make
```

Run the executable:

```bash
make run
```

Alternatively, run the compiled executable directly:

```bash
./life
```

To remove the executable and intermediate build files:

```bash
make clean
```

## Usage

### 1. Initialize the grid

Enter the number of rows and columns when prompted.

Use the arrow keys to move the cursor and press Enter to toggle a cell between alive and dead.

Press `E` to finish initialization and start the simulation.

### 2. Simulation controls

| Key | Action |
|---|---|
| Arrow keys | Move the cursor |
| Enter | Toggle the selected cell while editing or paused |
| E | Finish grid initialization and start |
| P | Pause or resume the simulation |
| N | Advance one generation while paused |
| V | Rewind one generation while paused |
| Q | Quit the simulation |

While paused, the interface displays the current generation and the number of steps taken during the current pause.

If a cycle is detected, the interface displays its length.

## Conway's Game of Life Rules

Each cell can be either alive or dead. Its next state depends on the number of live neighbors among the eight surrounding cells.

1. An alive cell with fewer than two live neighbors dies due to underpopulation.
2. An alive cell with two or three live neighbors survives.
3. An alive cell with more than three live neighbors dies due to overpopulation.
4. A dead cell with exactly three live neighbors becomes alive.

All cells update simultaneously at the end of each generation.

## Implementation

The project is organized into two main components:

### Simulation engine

The `GameOfLife` class manages the grid, generation history, and simulation rules.

It provides functionality for generating the next state, rewinding to a previous state, modifying cells, and detecting repeated configurations.

### Terminal interface

The terminal interface is implemented using `ncurses`.

It handles grid initialization, cursor movement, keyboard input, and rendering the simulation.

### Cycle detection

The cycle detector groups grid configurations by their number of live cells and compares their actual representations to verify repeated states.

This avoids incorrectly identifying different configurations as the same cycle due to hash collisions.

## Future Improvements

- Optimize generation history storage using bit-packed grids or delta encoding.
- Improve cycle detection and history management when rewinding.
- Add support for saving and loading grid configurations.
- Add automated tests for standard Game of Life patterns.

## License

This project is open source. Add a license file if you intend to distribute it under a specific license.

