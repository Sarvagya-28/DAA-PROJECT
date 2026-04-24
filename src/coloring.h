#ifndef COLORING_H
#define COLORING_H

#include "graph.h"

typedef enum {
    SOLVER_IDLE,
    SOLVER_RUNNING,
    SOLVER_PAUSED,
    SOLVER_DONE
} SolverState;

typedef struct {
    int colors[MAX_VERTICES];
    int bestColors[MAX_VERTICES];
    int bestK;
    int currentK; // Trying to color with currentK colors
    
    // Statistics
    long long nodesVisited;
    int recursionDepth;
    double startTime;
    double elapsedMs;

    // Control
    SolverState state;
    bool stepMode; // If true, pauses after each assignment
    int currentVertex; // Node currently being colored (for visualization)
    int conflictVertex; // Node that caused a conflict
    
    // Internal state for iterative deepening / backtracking
    int callStack[MAX_VERTICES]; // stores the order of vertices colored
    int colorTried[MAX_VERTICES]; // stores which color is currently being tried for a vertex
    int stackTop;
    bool foundSolution;
    
} ColoringSolver;

void Solver_Init(ColoringSolver* solver, const Graph* g);
void Solver_Start(ColoringSolver* solver, const Graph* g);
void Solver_Stop(ColoringSolver* solver);
void Solver_Step(ColoringSolver* solver, const Graph* g);
void Solver_RunToCompletion(ColoringSolver* solver, const Graph* g);

// Returns -1 if no vertex is available
int DSATUR_GetNextVertex(const Graph* g, const int* colors);

bool IsSafe(const Graph* g, const int* colors, int v, int c);

#endif // COLORING_H
