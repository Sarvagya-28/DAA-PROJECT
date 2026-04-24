#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>
#include <raylib.h>

#define MAX_VERTICES 150

typedef struct {
    int id; // unique id (often just its index, but can be useful for rendering logic)
    Vector2 position;
} Vertex;

typedef struct {
    int numVertices;
    int numEdges;
    Vertex vertices[MAX_VERTICES];
    bool edges[MAX_VERTICES][MAX_VERTICES];
} Graph;

void Graph_Init(Graph* g);
int Graph_AddVertex(Graph* g, Vector2 position);
void Graph_RemoveVertex(Graph* g, int vIdx);
void Graph_AddEdge(Graph* g, int u, int v);
void Graph_RemoveEdge(Graph* g, int u, int v);
void Graph_ClearEdges(Graph* g);
void Graph_ClearAll(Graph* g);

bool Graph_Load(Graph* g, const char* filename);
bool Graph_Save(const Graph* g, const char* filename);

// Generator functions
void Graph_GenerateRandom(Graph* g, int n, float p);

#endif // GRAPH_H
