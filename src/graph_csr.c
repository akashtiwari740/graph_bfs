
#include <stdlib.h>
#include "graph.h"

CSRGraph* convert_to_csr(Graph* g) {
    int total_vertex = g->num_vertices;
    int total_edge = 0;
    for(int i = 0; i < total_vertex; i++){
        Edge* edge_head = g->vertices[i].head;
        while(edge_head != NULL){
            total_edge++;
            edge_head = edge_head->next;
        }
    }
    
    CSRGraph* csrGraph = (CSRGraph*)malloc(sizeof(CSRGraph));
    csrGraph->num_vertices = total_vertex;
    csrGraph->num_edges = total_edge;
    csrGraph->row_ptr = (int*)malloc((total_vertex+1)*sizeof(int));
    csrGraph->col_idx = (int*)malloc((total_edge)*sizeof(int));

    int column_index = 0;
    csrGraph->row_ptr[0] = 0;
    for(int i = 0; i < total_vertex; i++){
        Edge* edge_head = g->vertices[i].head;
        while(edge_head != NULL){
            csrGraph->col_idx[column_index++] = edge_head->dst;
            edge_head = edge_head->next;
        }
        csrGraph->row_ptr[i+1] = column_index;
    }
    return csrGraph;

}

void free_csr(CSRGraph* g) { if (!g) return; free(g->row_ptr); free(g->col_idx); free(g); }
