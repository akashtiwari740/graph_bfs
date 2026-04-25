
#include <stdlib.h>
#include "graph.h"

int bfs_pointer(Graph* g, int source, int* dist) { 
    for (int i = 0; i < g->num_vertices; i++) {
        dist[i] = -1;
    }

    int* queue = (int*)malloc(g->num_vertices * sizeof(int));
    int front = 0;
    int rear = 0;

    dist[source] = 0;
    queue[rear++] = source;
    int vertex_visited = 1;
    
    while (front < rear) { 
        int curr = queue[front++];
        Edge* curr_edge = g->vertices[curr].head;
        while (curr_edge != NULL) {
            int neighbor = curr_edge->dst;
            if (dist[neighbor] == -1) {
                dist[neighbor] = dist[curr] + 1;
                queue[rear++] = neighbor;
                vertex_visited++;
            }
            curr_edge = curr_edge->next;
        }
    }
    free(queue);
    
    return vertex_visited;
}
