/*
   CSE106 Project - graphTheory.h
   Student ID: 2026-02-60-507
   This header file declares the graph theory functions.
   Nodes are numbered 0, 1, 2, ... N-1
   Both create functions return dynamically allocated memory.
   User must free the memory after using it (see user manual).
*/

#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/* Purpose: creates a random edge list of a graph.
   Parameters: N = number of nodes, E = number of edges (both int)
   Returns: pointer to E x 2 array. Row i has two end nodes of edge i.
            Returns NULL if input is outside limits.
   Input limits: 1 <= N <= 100, 0 <= E <= N(N-1)/2
*/
int **createGraph(int N, int E);

/* Purpose: creates a random adjacency matrix of a graph.
   Parameters: N = number of nodes, E = number of edges,
               Directed = 1 for directed graph, 0 for undirected graph (int)
   Returns: pointer to N x N matrix. Entry [u][v] is 1 if edge u->v exists, else 0.
            Returns NULL if input is outside limits.
   Input limits: 1 <= N <= 100,
                 0 <= E <= N(N-1)/2 if undirected,
                 0 <= E <= N(N-1) if directed
*/
int **createAdjacencyMatrix(int N, int E, int Directed);

/* Purpose: prints degree of every node from an adjacency matrix.
   Parameters: N = number of nodes,
               adjMatrix = N x N adjacency matrix,
               Directed = 1 for directed, 0 for undirected (int)
   Returns: nothing (void). Prints one line per node.
            Prints an error message if input is invalid.
   Input limits: same as createAdjacencyMatrix
*/
void printDegree(int N, int **adjMatrix, int Directed);

#endif
