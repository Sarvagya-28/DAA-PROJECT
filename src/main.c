#include <raylib.h>
#include "graph.h"
#include "coloring.h"
#include "gui.h"

int main(void) {
    // Enable MSAA 4x and High DPI for macOS retina displays
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    
    InitWindow(1280, 720, "Graph Coloring (Chromatic Number) using Backtracking");
    SetTargetFPS(60);

    Graph graph;
    Graph_Init(&graph);

    // Initial graph
    Graph_GenerateRandom(&graph, 10, 0.3f);

    ColoringSolver solver;
    Solver_Init(&solver, &graph);

    GuiState gui;
    Gui_Init(&gui);

    while (!WindowShouldClose()) {
        // Handle logic & drawing in gui.c
        BeginDrawing();
        Gui_UpdateAndDraw(&gui, &graph, &solver);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
