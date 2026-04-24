#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void Graph_Init(Graph* g) {
    g->numVertices = 0;
    g->numEdges = 0;
    memset(g->edges, 0, sizeof(g->edges));
}

int Graph_AddVertex(Graph* g, Vector2 position) {
    if (g->numVertices >= MAX_VERTICES) return -1;
    int idx = g->numVertices++;
    g->vertices[idx].id = idx;
    g->vertices[idx].position = position;
    return idx;
}

void Graph_RemoveVertex(Graph* g, int vIdx) {
    if (vIdx < 0 || vIdx >= g->numVertices) return;

    // Remove edges connected to this vertex
    for (int i = 0; i < g->numVertices; i++) {
        if (g->edges[vIdx][i]) {
            g->edges[vIdx][i] = false;
            g->edges[i][vIdx] = false;
            g->numEdges--;
        }
    }

    // Shift vertices and adjacency matrix to fill the gap
    for (int i = vIdx; i < g->numVertices - 1; i++) {
        g->vertices[i] = g->vertices[i + 1];
        g->vertices[i].id = i; // update id

        for (int j = 0; j < g->numVertices; j++) {
            g->edges[i][j] = g->edges[i + 1][j];
            g->edges[j][i] = g->edges[j][i + 1];
        }
    }

    // Clear the last row and column just in case
    for (int j = 0; j < g->numVertices; j++) {
        g->edges[g->numVertices - 1][j] = false;
        g->edges[j][g->numVertices - 1] = false;
    }

    g->numVertices--;
}

void Graph_AddEdge(Graph* g, int u, int v) {
    if (u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices || u == v) return;
    if (!g->edges[u][v]) {
        g->edges[u][v] = true;
        g->edges[v][u] = true;
        g->numEdges++;
    }
}

void Graph_RemoveEdge(Graph* g, int u, int v) {
    if (u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices) return;
    if (g->edges[u][v]) {
        g->edges[u][v] = false;
        g->edges[v][u] = false;
        g->numEdges--;
    }
}

void Graph_ClearEdges(Graph* g) {
    memset(g->edges, 0, sizeof(g->edges));
    g->numEdges = 0;
}

void Graph_ClearAll(Graph* g) {
    Graph_Init(g);
}

bool Graph_Load(Graph* g, const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) return false;

    int n, m;
    if (fscanf(f, "%d %d", &n, &m) != 2) {
        fclose(f);
        return false;
    }

    if (n > MAX_VERTICES) n = MAX_VERTICES;

    Graph_Init(g);

    for (int i = 0; i < n; i++) {
        int id;
        float x, y;
        if (fscanf(f, "%d %f %f", &id, &x, &y) == 3) {
            Graph_AddVertex(g, (Vector2){x, y});
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        if (fscanf(f, "%d %d", &u, &v) == 2) {
            Graph_AddEdge(g, u, v);
        }
    }

    fclose(f);
    return true;
}

bool Graph_Save(const Graph* g, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) return false;

    fprintf(f, "%d %d\n", g->numVertices, g->numEdges);
    for (int i = 0; i < g->numVertices; i++) {
        fprintf(f, "%d %.2f %.2f\n", i, g->vertices[i].position.x, g->vertices[i].position.y);
    }

    for (int i = 0; i < g->numVertices; i++) {
        for (int j = i + 1; j < g->numVertices; j++) {
            if (g->edges[i][j]) {
                fprintf(f, "%d %d\n", i, j);
            }
        }
    }

    fclose(f);
    return true;
}

void Graph_GenerateRandom(Graph* g, int n, float p) {
    Graph_Init(g);
    if (n > MAX_VERTICES) n = MAX_VERTICES;

    // Calculate center and radius for circular layout
    float centerX = 400.0f; // Approx canvas center X
    float centerY = 300.0f; // Approx canvas center Y
    float radius = 200.0f;

    for (int i = 0; i < n; i++) {
        float angle = ((float)i / n) * 2.0f * PI;
        Vector2 pos = {
            centerX + cosf(angle) * radius,
            centerY + sinf(angle) * radius
        };
        Graph_AddVertex(g, pos);
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            float rand_val = (float)GetRandomValue(0, 100) / 100.0f;
            if (rand_val < p) {
                Graph_AddEdge(g, i, j);
            }
        }
    }
}
