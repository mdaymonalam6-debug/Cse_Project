/*
   CSE106 Project - graphTheory.c
   Student ID: 2026-02-60-507
   Here I implemented all functions declared in graphTheory.h
*/

#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* I seed the random generator only one time inside library.
   A static variable remembers if seeding is already done.
   First call: srand(time(NULL)) is called.
   Next calls: rand() continues from previous state, so two calls
   in same program do not give same graph.
   I did this so user does not need to remember calling srand().
*/
static void seedOnce(void)
{
    static int seeded = 0;
    if (seeded == 0)
    {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
}

/* This helper makes list of all possible edges, then shuffles it
   using Fisher-Yates shuffle, and returns first E edges.
   Why this method?
   - No self-loop because I never add (u,u)
   - No repeated edge because list has each possible edge only one time
   - Works fast even when E is close to maximum. If I tried random
     picking with retry, last edges would take very long time.
   For undirected: possible edges are (0,1),(0,2)... (u<v)
   For directed: possible edges are all (u,v) where u != v

   edges parameter: a flat array, edges[2*i] and edges[2*i+1] is ith edge.
   total parameter: total number of possible edges.
   This helper only used in this file, so I made it static.
*/
static void makeRandomEdges(int N, int E, int Directed, int *flatEdges, int total)
{
    int idx = 0;

    if (Directed == 1)
    {
        for (int u = 0; u < N; u++)
        {
            for (int v = 0; v < N; v++)
            {
                if (u != v)
                {
                    flatEdges[2 * idx] = u;
                    flatEdges[2 * idx + 1] = v;
                    idx++;
                }
            }
        }
    }
    else
    {
        for (int u = 0; u < N; u++)
        {
            for (int v = u + 1; v < N; v++)
            {
                flatEdges[2 * idx] = u;
                flatEdges[2 * idx + 1] = v;
                idx++;
            }
        }
    }

    /* Fisher-Yates shuffle */
    for (int i = total - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int temp1 = flatEdges[2 * i];
        int temp2 = flatEdges[2 * i + 1];
        flatEdges[2 * i] = flatEdges[2 * j];
        flatEdges[2 * i + 1] = flatEdges[2 * j + 1];
        flatEdges[2 * j] = temp1;
        flatEdges[2 * j + 1] = temp2;
    }

    /* note: only first E edges will be used by caller */
    (void)E;
}

int **createGraph(int N, int E)
{
    if (N < 1 || N > 100 || E < 0)
        return NULL;

    int total = N * (N - 1) / 2;
    if (E > total)
        return NULL;

    seedOnce();

    /* allocate return array: E rows, 2 columns each.
       If E==0 I still allocate 1 row pointer so free() is safe,
       but user should not read any row in that case.
    */
    int **edges = (int **)malloc(sizeof(int *) * (E > 0 ? E : 1));
    if (edges == NULL)
        return NULL;

    for (int i = 0; i < E; i++)
    {
        edges[i] = (int *)malloc(sizeof(int) * 2);
        if (edges[i] == NULL)
        {
            for (int k = 0; k < i; k++)
                free(edges[k]);
            free(edges);
            return NULL;
        }
    }

    if (E == 0)
        return edges;

    int *all = (int *)malloc(sizeof(int) * 2 * total);
    if (all == NULL)
    {
        for (int i = 0; i < E; i++)
            free(edges[i]);
        free(edges);
        return NULL;
    }

    makeRandomEdges(N, E, 0, all, total);

    for (int i = 0; i < E; i++)
    {
        edges[i][0] = all[2 * i];
        edges[i][1] = all[2 * i + 1];
    }

    free(all);
    return edges;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (Directed != 0 && Directed != 1)
        return NULL;
    if (N < 1 || N > 100 || E < 0)
        return NULL;

    int total;
    if (Directed == 1)
        total = N * (N - 1);
    else
        total = N * (N - 1) / 2;

    if (E > total)
        return NULL;

    seedOnce();

    /* allocate N x N matrix, first fill all 0 */
    int **mat = (int **)malloc(sizeof(int *) * N);
    if (mat == NULL)
        return NULL;

    for (int i = 0; i < N; i++)
    {
        mat[i] = (int *)malloc(sizeof(int) * N);
        if (mat[i] == NULL)
        {
            for (int k = 0; k < i; k++)
                free(mat[k]);
            free(mat);
            return NULL;
        }
        for (int j = 0; j < N; j++)
            mat[i][j] = 0;
    }

    if (E == 0)
        return mat;

    int *all = (int *)malloc(sizeof(int) * 2 * total);
    if (all == NULL)
    {
        for (int i = 0; i < N; i++)
            free(mat[i]);
        free(mat);
        return NULL;
    }

    makeRandomEdges(N, E, Directed, all, total);

    for (int i = 0; i < E; i++)
    {
        int u = all[2 * i];
        int v = all[2 * i + 1];
        mat[u][v] = 1;
        if (Directed == 0)
            mat[v][u] = 1;
    }

    free(all);
    return mat;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (Directed != 0 && Directed != 1)
    {
        printf("Error: Directed must be 0 or 1.\n");
        return;
    }
    if (N < 1 || N > 100)
    {
        printf("Error: N must be between 1 and 100.\n");
        return;
    }
    if (adjMatrix == NULL)
    {
        printf("Error: adjacency matrix is NULL.\n");
        return;
    }

    if (Directed == 0)
    {
        for (int i = 0; i < N; i++)
        {
            int degree = 0;
            for (int j = 0; j < N; j++)
            {
                if (adjMatrix[i][j] == 1)
                    degree++;
            }
            printf("Node %d: degree = %d\n", i, degree);
        }
    }
    else
    {
        for (int i = 0; i < N; i++)
        {
            int inDegree = 0;
            int outDegree = 0;
            for (int j = 0; j < N; j++)
            {
                if (adjMatrix[i][j] == 1)
                    outDegree++; /* row i */

                if (adjMatrix[j][i] == 1)
                    inDegree++; /* column i */
            }
            printf("Node %d: in-degree = %d, out-degree = %d\n", i, inDegree, outDegree);
        }
    }
}
