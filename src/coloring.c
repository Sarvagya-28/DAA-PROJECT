#include "coloring.h"
#include <string.h>

void Solver_Init(ColoringSolver* solver, const Graph* g) {
    memset(solver->colors, 0, sizeof(solver->colors));
    memset(solver->bestColors, 0, sizeof(solver->bestColors));
    solver->bestK = g->numVertices;
    solver->currentK = 1;
    solver->nodesVisited = 0;
    solver->recursionDepth = 0;
    solver->elapsedMs = 0;
    solver->state = SOLVER_IDLE;
    solver->stepMode = false;
    solver->currentVertex = -1;
    solver->conflictVertex = -1;
    solver->stackTop = 0;
    solver->foundSolution = false;
    memset(solver->callStack, -1, sizeof(solver->callStack));
    memset(solver->colorTried, 0, sizeof(solver->colorTried));
}

void Solver_Start(ColoringSolver* solver, const Graph* g) {
    if (g->numVertices == 0) return;
    Solver_Init(solver, g);
    solver->state = SOLVER_RUNNING;
    solver->startTime = GetTime();
    solver->currentK = 1; // Start Iterative Deepening
    
    // Initialize the stack with the first vertex
    solver->stackTop = 0;
    solver->callStack[solver->stackTop] = DSATUR_GetNextVertex(g, solver->colors);
    solver->colorTried[solver->stackTop] = 1;
    solver->currentVertex = solver->callStack[solver->stackTop];
}

void Solver_Stop(ColoringSolver* solver) {
    solver->state = SOLVER_IDLE;
    solver->currentVertex = -1;
    solver->conflictVertex = -1;
}

int DSATUR_GetNextVertex(const Graph* g, const int* colors) {
    int maxSat = -1;
    int maxDeg = -1;
    int bestVertex = -1;

    for (int i = 0; i < g->numVertices; i++) {
        if (colors[i] == 0) { // Uncolored
            // Calculate saturation degree (number of distinct colors among neighbors)
            bool colorSeen[MAX_VERTICES + 1] = {false};
            int sat = 0;
            int deg = 0;
            for (int j = 0; j < g->numVertices; j++) {
                if (g->edges[i][j]) {
                    deg++;
                    if (colors[j] != 0 && !colorSeen[colors[j]]) {
                        colorSeen[colors[j]] = true;
                        sat++;
                    }
                }
            }

            if (sat > maxSat || (sat == maxSat && deg > maxDeg)) {
                maxSat = sat;
                maxDeg = deg;
                bestVertex = i;
            }
        }
    }
    return bestVertex;
}

bool IsSafe(const Graph* g, const int* colors, int v, int c) {
    for (int i = 0; i < g->numVertices; i++) {
        if (g->edges[v][i] && colors[i] == c) {
            return false;
        }
    }
    return true;
}

// Perform one step of the iterative backtracking algorithm
void Solver_Step(ColoringSolver* solver, const Graph* g) {
    if (solver->state != SOLVER_RUNNING || g->numVertices == 0) return;

    solver->nodesVisited++;
    solver->recursionDepth = solver->stackTop;
    solver->conflictVertex = -1;

    // If we have found a solution for the current k, check if we need to continue
    if (solver->foundSolution) {
        solver->bestK = solver->currentK;
        memcpy(solver->bestColors, solver->colors, sizeof(solver->colors));
        
        solver->state = SOLVER_DONE;
        solver->elapsedMs = (GetTime() - solver->startTime) * 1000.0;
        solver->currentVertex = -1;
        return;
    }

    if (solver->stackTop < 0) {
        // Backtracking exhausted for currentK
        solver->currentK++;
        if (solver->currentK > g->numVertices) {
            solver->state = SOLVER_DONE;
            solver->elapsedMs = (GetTime() - solver->startTime) * 1000.0;
            return; // Should not happen, k=N is always solvable
        }
        // Reset state for new k
        memset(solver->colors, 0, sizeof(solver->colors));
        solver->stackTop = 0;
        solver->callStack[solver->stackTop] = DSATUR_GetNextVertex(g, solver->colors);
        solver->colorTried[solver->stackTop] = 1;
        solver->currentVertex = solver->callStack[solver->stackTop];
        return;
    }

    int v = solver->callStack[solver->stackTop];
    int c = solver->colorTried[solver->stackTop];

    if (c > solver->currentK) {
        // Exceeded allowed colors, backtrack
        solver->colors[v] = 0;
        solver->stackTop--;
        if (solver->stackTop >= 0) {
            solver->colorTried[solver->stackTop]++;
            solver->currentVertex = solver->callStack[solver->stackTop];
        }
        return;
    }

    if (IsSafe(g, solver->colors, v, c)) {
        // Assign color
        solver->colors[v] = c;
        int nextV = DSATUR_GetNextVertex(g, solver->colors);
        
        if (nextV == -1) {
            // All vertices colored!
            solver->foundSolution = true;
        } else {
            // Move to next vertex
            solver->stackTop++;
            solver->callStack[solver->stackTop] = nextV;
            solver->colorTried[solver->stackTop] = 1;
            solver->currentVertex = nextV;
        }
    } else {
        // Highlight conflict
        for (int i = 0; i < g->numVertices; i++) {
            if (g->edges[v][i] && solver->colors[i] == c) {
                solver->conflictVertex = i;
                break;
            }
        }
        // Try next color
        solver->colorTried[solver->stackTop]++;
    }
    
    solver->elapsedMs = (GetTime() - solver->startTime) * 1000.0;
    if (solver->stepMode) {
        solver->state = SOLVER_PAUSED;
    }
}

void Solver_RunToCompletion(ColoringSolver* solver, const Graph* g) {
    if (solver->state == SOLVER_IDLE) {
        Solver_Start(solver, g);
    }
    solver->stepMode = false;
    solver->state = SOLVER_RUNNING;
    
    // Turn off vsync and run as fast as possible in this frame
    while (solver->state == SOLVER_RUNNING) {
        Solver_Step(solver, g);
    }
}
