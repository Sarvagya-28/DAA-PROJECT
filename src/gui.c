#include "gui.h"
#include "ui.h"
#include "utils.h"
#include <math.h>

#define PANEL_WIDTH 320

void Gui_Init(GuiState* state) {
    state->mode = MODEchatgpt_ADD_VERTEX;
    state->selectedVertex1 = -1;
    state->draggingVertex = -1;
    state->stepsPerSecond = 5.0f;
    state->visualizeSearch = true;
    state->timeSinceLastStep = 0.0f;
    state->genN = 10.0f;
    state->genP = 0.3f;
    state->showSidebar = true;
}

// Helper to get vertex under mouse
static int GetHoveredVertex(const Graph* graph, Vector2 mousePos, float radius) {
    for (int i = 0; i < graph->numVertices; i++) {
        if (CheckCollisionPointCircle(mousePos, graph->vertices[i].position, radius)) {
            return i;
        }
    }
    return -1;
}

void Gui_UpdateAndDraw(GuiState* state, Graph* graph, ColoringSolver* solver) {
    float screenW = GetScreenWidth();
    float screenH = GetScreenHeight();
    Vector2 mousePos = GetMousePosition();
    float vertexRadius = 20.0f;

    // --- LOGIC UPDATE ---
    
    Rectangle toggleBtnBounds = state->showSidebar ? (Rectangle){ PANEL_WIDTH - 40, 10, 30, 30 } : (Rectangle){ 10, 10, 30, 30 };
    bool overPanel = state->showSidebar ? (mousePos.x < PANEL_WIDTH) : CheckCollisionPointRec(mousePos, toggleBtnBounds);

    if (solver->state == SOLVER_RUNNING && state->visualizeSearch) {
        state->timeSinceLastStep += GetFrameTime();
        float timePerStep = 1.0f / state->stepsPerSecond;
        if (state->timeSinceLastStep >= timePerStep) {
            Solver_Step(solver, graph);
            state->timeSinceLastStep = 0.0f;
        }
    }

    // Interaction only allowed when idle or done
    if ((solver->state == SOLVER_IDLE || solver->state == SOLVER_DONE) && !overPanel) {
        int hovered = GetHoveredVertex(graph, mousePos, vertexRadius);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (state->mode == MODE_ADD_VERTEX) {
                if (hovered == -1) Graph_AddVertex(graph, mousePos);
            } else if (state->mode == MODE_ADD_EDGE) {
                if (hovered != -1) state->selectedVertex1 = hovered;
            } else if (state->mode == MODE_DELETE) {
                if (hovered != -1) Graph_RemoveVertex(graph, hovered);
            } else if (state->mode == MODE_DRAG) {
                if (hovered != -1) state->draggingVertex = hovered;
            }
        }

        if (state->mode == MODE_ADD_EDGE && state->selectedVertex1 != -1) {
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                if (hovered != -1 && hovered != state->selectedVertex1) {
                    Graph_AddEdge(graph, state->selectedVertex1, hovered);
                }
                state->selectedVertex1 = -1;
            }
        }

        if (state->mode == MODE_DRAG && state->draggingVertex != -1) {
            graph->vertices[state->draggingVertex].position = mousePos;
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                state->draggingVertex = -1;
            }
        }
    } else {
        // Reset interaction state if mouse goes over panel or solver is running
        state->selectedVertex1 = -1;
        state->draggingVertex = -1;
    }

    // --- DRAWING ---
    ClearBackground((Color){ 15, 15, 18, 255 }); // Dark dark canvas background

    // Draw Edges
    for (int i = 0; i < graph->numVertices; i++) {
        for (int j = i + 1; j < graph->numVertices; j++) {
            if (graph->edges[i][j]) {
                Color edgeColor = (Color){ 80, 80, 90, 255 };
                DrawLineEx(graph->vertices[i].position, graph->vertices[j].position, 3.0f, edgeColor);
            }
        }
    }

    // Draw active edge creation line
    if (state->mode == MODE_ADD_EDGE && state->selectedVertex1 != -1 && !overPanel) {
        DrawLineEx(graph->vertices[state->selectedVertex1].position, mousePos, 3.0f, UI_ACCENT_COLOR);
    }

    // Draw Vertices
    int hoveredVertex = overPanel ? -1 : GetHoveredVertex(graph, mousePos, vertexRadius);
    const int* colorsToDraw = (solver->state == SOLVER_DONE) ? solver->bestColors : solver->colors;

    for (int i = 0; i < graph->numVertices; i++) {
        Vector2 pos = graph->vertices[i].position;
        Color vColor = GetColorForIndex(colorsToDraw[i]);
        
        // Outline for current node or conflict
        if (solver->state == SOLVER_RUNNING || solver->state == SOLVER_PAUSED) {
            if (i == solver->currentVertex) {
                DrawCircleV(pos, vertexRadius + 6, YELLOW);
            } else if (i == solver->conflictVertex) {
                DrawCircleV(pos, vertexRadius + 6, RED);
            }
        }

        if (i == hoveredVertex && (solver->state == SOLVER_IDLE || solver->state == SOLVER_DONE)) {
            DrawCircleV(pos, vertexRadius + 4, WHITE);
        }

        DrawCircleV(pos, vertexRadius, vColor);
        DrawCircleLines(pos.x, pos.y, vertexRadius, (Color){200, 200, 200, 255});

        const char* text = TextFormat("%d", i);
        int tw = MeasureText(text, 20);
        DrawText(text, pos.x - tw/2, pos.y - 10, 20, BLACK);
    }

    // --- UI PANEL ---
    if (state->showSidebar) {
        Rectangle panelRec = { 0, 0, PANEL_WIDTH, screenH };
        DrawRectangleRec(panelRec, UI_BG_COLOR);
    DrawRectangleLinesEx(panelRec, 1.0f, (Color){ 60, 60, 70, 255 });

    int py = 20;
    DrawText("Graph Coloring", 20, py, 24, UI_ACCENT_COLOR);
    DrawText("Backtracking + DSATUR", 20, py + 30, 16, UI_TEXT_COLOR);
    py += 70;

    // Mode Selection
    DrawText("Interaction Mode:", 20, py, 16, UI_TEXT_COLOR);
    py += 25;
    
    Rectangle btnAddV = { 20, py, 130, 35 };
    Rectangle btnAddE = { 160, py, 130, 35 };
    py += 45;
    Rectangle btnDel = { 20, py, 130, 35 };
    Rectangle btnDrag = { 160, py, 130, 35 };
    py += 50;

    if (state->mode == MODE_ADD_VERTEX) DrawRectangleRoundedLinesEx(btnAddV, 0.2f, 8, 3, UI_ACCENT_COLOR);
    if (GuiButton(btnAddV, "Add Vertex")) { state->mode = MODE_ADD_VERTEX; Solver_Stop(solver); }

    if (state->mode == MODE_ADD_EDGE) DrawRectangleRoundedLinesEx(btnAddE, 0.2f, 8, 3, UI_ACCENT_COLOR);
    if (GuiButton(btnAddE, "Add Edge")) { state->mode = MODE_ADD_EDGE; Solver_Stop(solver); }

    if (state->mode == MODE_DELETE) DrawRectangleRoundedLinesEx(btnDel, 0.2f, 8, 3, UI_ACCENT_COLOR);
    if (GuiButton(btnDel, "Delete")) { state->mode = MODE_DELETE; Solver_Stop(solver); }

    if (state->mode == MODE_DRAG) DrawRectangleRoundedLinesEx(btnDrag, 0.2f, 8, 3, UI_ACCENT_COLOR);
    if (GuiButton(btnDrag, "Drag")) { state->mode = MODE_DRAG; }

    DrawLine(20, py, PANEL_WIDTH - 20, py, (Color){60, 60, 70, 255});
    py += 20;

    // Graph Generation / IO
    GuiSlider((Rectangle){ 20, py + 20, PANEL_WIDTH - 80, 15 }, &state->genN, 3.0f, 100.0f, "Random Nodes");
    py += 45;
    GuiSlider((Rectangle){ 20, py + 20, PANEL_WIDTH - 80, 15 }, &state->genP, 0.05f, 1.0f, "Edge Probability");
    py += 45;
    if (GuiButton((Rectangle){ 20, py, PANEL_WIDTH - 40, 35 }, "Generate Random Graph")) {
        Graph_GenerateRandom(graph, (int)state->genN, state->genP);
        Solver_Stop(solver);
    }
    py += 45;
    
    if (GuiButton((Rectangle){ 20, py, 130, 30 }, "Save graph.txt")) {
        Graph_Save(graph, "graph.txt");
    }
    if (GuiButton((Rectangle){ 160, py, 130, 30 }, "Load graph.txt")) {
        Graph_Load(graph, "graph.txt");
        Solver_Stop(solver);
    }
    py += 40;

    DrawLine(20, py, PANEL_WIDTH - 20, py, (Color){60, 60, 70, 255});
    py += 20;

    // Solver Controls
    DrawText("Solver Controls:", 20, py, 18, UI_ACCENT_COLOR);
    py += 30;

    GuiCheckbox((Rectangle){ 20, py, 20, 20 }, &state->visualizeSearch, "Visualize Search");
    py += 35;
    
    GuiSlider((Rectangle){ 20, py + 20, PANEL_WIDTH - 80, 15 }, &state->stepsPerSecond, 1.0f, 100.0f, "Animation Speed (steps/s)");
    py += 50;

    if (solver->state == SOLVER_IDLE || solver->state == SOLVER_DONE) {
        if (GuiButton((Rectangle){ 20, py, PANEL_WIDTH - 40, 40 }, "Find Min Colors (Run)")) {
            if (!state->visualizeSearch) {
                Solver_RunToCompletion(solver, graph);
            } else {
                Solver_Start(solver, graph);
            }
        }
    } else {
        if (solver->state == SOLVER_RUNNING) {
            if (GuiButton((Rectangle){ 20, py, PANEL_WIDTH - 40, 40 }, "Pause")) {
                solver->state = SOLVER_PAUSED;
            }
        } else if (solver->state == SOLVER_PAUSED) {
            if (GuiButton((Rectangle){ 20, py, 130, 40 }, "Resume")) {
                solver->state = SOLVER_RUNNING;
            }
            if (GuiButton((Rectangle){ 160, py, 130, 40 }, "Step")) {
                solver->stepMode = true;
                solver->state = SOLVER_RUNNING;
            }
        }
    }
    py += 50;

    if (solver->state != SOLVER_IDLE) {
        if (GuiButton((Rectangle){ 20, py, PANEL_WIDTH - 40, 35 }, "Stop / Reset")) {
            Solver_Stop(solver);
        }
    }
    py += 45;

    // Stats
    DrawLine(20, py, PANEL_WIDTH - 20, py, (Color){60, 60, 70, 255});
    py += 20;
    DrawText("Statistics:", 20, py, 18, UI_ACCENT_COLOR);
    py += 25;

    const char* statusStr = "IDLE";
    Color statusColor = GRAY;
    if (solver->state == SOLVER_RUNNING) { statusStr = "RUNNING"; statusColor = YELLOW; }
    else if (solver->state == SOLVER_PAUSED) { statusStr = "PAUSED"; statusColor = ORANGE; }
    else if (solver->state == SOLVER_DONE) { statusStr = "DONE"; statusColor = GREEN; }

    DrawText(TextFormat("State: %s", statusStr), 20, py, 16, statusColor); py += 20;
    DrawText(TextFormat("Vertices: %d", graph->numVertices), 20, py, 16, UI_TEXT_COLOR); py += 20;
    DrawText(TextFormat("Edges: %d", graph->numEdges), 20, py, 16, UI_TEXT_COLOR); py += 20;
    
    if (solver->state != SOLVER_IDLE) {
        DrawText(TextFormat("Testing k: %d", solver->currentK), 20, py, 16, UI_TEXT_COLOR); py += 20;
        DrawText(TextFormat("Recursion Depth: %d", solver->recursionDepth), 20, py, 16, UI_TEXT_COLOR); py += 20;
        DrawText(TextFormat("Nodes Visited: %lld", solver->nodesVisited), 20, py, 16, UI_TEXT_COLOR); py += 20;
        DrawText(TextFormat("Time Elapsed: %s", FormatTime(solver->elapsedMs)), 20, py, 16, UI_TEXT_COLOR); py += 20;
    }
    
    if (solver->state == SOLVER_DONE) {
        DrawText(TextFormat("Optimal Colors (x): %d", solver->bestK), 20, py, 18, GREEN); py += 20;
    }
    } // End of if (state->showSidebar)

    if (GuiButton(toggleBtnBounds, state->showSidebar ? "<<" : ">>")) {
        state->showSidebar = !state->showSidebar;
    }
}
