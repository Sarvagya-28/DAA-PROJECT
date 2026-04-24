# Graph Coloring (Chromatic Number) using Backtracking

A complete C (C11) project for computing the Chromatic Number of a graph using Backtracking with DSATUR heuristics, visualized interactively using raylib.

## Requirements

- macOS (Apple Silicon or Intel)
- CMake
- `raylib`

## Installation

Ensure you have the required dependencies installed via Homebrew:

```bash
brew install raylib cmake pkg-config
```

## Building the Project

Configure and build the project using CMake:

```bash
cmake -S . -B build
cmake --build build
```

## Running the Application

Execute the compiled application:

```bash
./build/GraphColoring
```

## Features
- **Interactive Graph Creation:** Add vertices, add edges, and drag nodes around the canvas.
- **Algorithm Visualization:** See the backtracking algorithm run in real-time, step-by-step, or run it to completion instantly.
- **DSATUR Heuristic:** Efficient coloring using dynamic saturation degree pruning.
- **Iterative Deepening:** Finds the optimal chromatic number (minimum `k`).
- **Graph I/O:** Save and load custom graphs directly from the UI.
