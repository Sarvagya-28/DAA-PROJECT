#ifndef GUI_H
#define GUI_H

#include "graph.h"
#include "coloring.h"

typedef enum {
    MODE_ADD_VERTEX,
    MODE_ADD_EDGE,
    MODE_DELETE,
    MODE_DRAG
} InteractionMode;

typedef struct {
    InteractionMode mode;
    int selectedVertex1; // For adding edges
    int draggingVertex;  // For dragging
    
    // Animation/Solver Control
    float stepsPerSecond;
    bool visualizeSearch;
    float timeSinceLastStep;
    
    // Generator Control
    float genN;
    float genP;
    
    // UI Control
    bool showSidebar;
} GuiState;

void Gui_Init(GuiState* state);
void Gui_UpdateAndDraw(GuiState* state, Graph* graph, ColoringSolver* solver);

#endif // GUI_H
