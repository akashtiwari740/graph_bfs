
#include <stdlib.h>
#include "graph.h"

int bfs_csr(CSRGraph* g, int source, int* dist) {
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
        for(int j = g->row_ptr[curr]; j < g->row_ptr[curr+1]; j++){
            int neighbour = g->col_idx[j];
            if(dist[neighbour] == -1){
                dist[neighbour] = dist[curr]+1;
                queue[rear++] = neighbour;
                vertex_visited++;
            }
        }
    }
    free(queue);
    
    return vertex_visited;
}
