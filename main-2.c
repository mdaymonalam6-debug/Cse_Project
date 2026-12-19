/*
   CSE106 Project - main.c (test program, not part of library)
   Name: Md Irfan Farabi
   Student ID: 2026-02-60-507
   Section: 12
   Date: 14/12/2026

   This program tests all functions from numberTheory and graphTheory.
   Compile with:
   gcc -Wall main.c numberTheory.c graphTheory.c -o project
*/

#include <stdio.h>
#include <stdlib.h>
#include "numberTheory.h"
#include "graphTheory.h"

/* helper only for this test program, to free memory easily */
static void freeGraph(int **g, int rows)
{
    if (g == NULL)
        return;
    for (int i = 0; i < rows; i++)
        free(g[i]);
    free(g);
}

static void printMatrix(int **mat, int N)
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%d ", mat[i][j]);
        printf("\n");
    }
}

int main(void)
{
    /* Student ID printed first line - needed for project screenshots */
    printf("Student ID: 2026-02-60-507\n");
    printf("Name: Md Irfan Farabi | Section: 12\n");
    printf("CSE106 Project Test Program\n\n");

    /* ---------------- Number Theory Tests ---------------- */

    printf("=== Number Theory Tests ===\n\n");

    printf("--- GCD Tests ---\n");
    printf("GCD(48, 18) = %lld  (expected 6)\n", GCD(48, 18));
    printf("GCD(0, 12) = %lld  (expected 12)\n", GCD(0, 12));
    printf("GCD(0, 0) = %lld  (expected 0)\n", GCD(0, 0));
    printf("GCD(1000000000000000000, 600000000000000000) = %lld  (expected 200000000000000000)\n",
           GCD(1000000000000000000LL, 600000000000000000LL));
    printf("\n");

    printf("--- isPrime Tests ---\n");
    printf("isPrime(0) = %s  (expected false)\n", isPrime(0) ? "true" : "false");
    printf("isPrime(1) = %s  (expected false)\n", isPrime(1) ? "true" : "false");
    printf("isPrime(29) = %s  (expected true)\n", isPrime(29) ? "true" : "false");
    printf("isPrime(27) = %s  (expected false, 27 = 3*3*3)\n", isPrime(27) ? "true" : "false");
    printf("isPrime(999999999989) = %s  (expected true, prime close to 10^12)\n",
           isPrime(999999999989LL) ? "true" : "false");
    printf("\n");

    printf("--- nPr Tests ---\n");
    printf("nPr(5, 0) = %lld  (expected 1)\n", nPr(5, 0));
    printf("nPr(5, 2) = %lld  (expected 20)\n", nPr(5, 2));
    printf("nPr(20, 20) = %lld  (expected 2432902008176640000)\n", nPr(20, 20));
    printf("nPr(5, 7) = %lld  (expected 0, because r > n)\n", nPr(5, 7));
    printf("nPr(-3, 2) = %lld  (expected -1, invalid input)\n", nPr(-3, 2));
    printf("nPr(21, 2) = %lld  (expected -1, n above limit 20)\n", nPr(21, 2));
    printf("\n");

    printf("--- nCr Tests ---\n");
    printf("nCr(5, 0) = %lld  (expected 1)\n", nCr(5, 0));
    printf("nCr(5, 5) = %lld  (expected 1)\n", nCr(5, 5));
    printf("nCr(10, 3) = %lld  (expected 120)\n", nCr(10, 3));
    printf("nCr(60, 30) = %lld  (expected 118264581564861424)\n", nCr(60, 30));
    printf("nCr(61, 2) = %lld  (expected -1, n above limit 60)\n", nCr(61, 2));
    printf("nCr(4, -1) = %lld  (expected -1, invalid input)\n", nCr(4, -1));
    printf("\n");

    /* ---------------- Graph Theory Tests ---------------- */

    printf("=== Graph Theory Tests ===\n\n");

    /* Test 1: createGraph N=5, E=4 */
    printf("--- Test 1: createGraph(N=5, E=4) ---\n");
    int **edges = createGraph(5, 4);
    if (edges == NULL)
    {
        printf("Error: createGraph returned NULL\n");
    }
    else
    {
        for (int i = 0; i < 4; i++)
        {
            printf("Edge %d: %d - %d\n", i, edges[i][0], edges[i][1]);
        }
        freeGraph(edges, 4);
    }
    printf("\n");

    /* Test 2: undirected matrix N=5, E=6, run two times */
    printf("--- Test 2a: Undirected Graph N=5, E=6 (1st run) ---\n");
    int **mat1 = createAdjacencyMatrix(5, 6, 0);
    if (mat1 == NULL)
    {
        printf("Error: createAdjacencyMatrix returned NULL\n");
    }
    else
    {
        printMatrix(mat1, 5);
        printDegree(5, mat1, 0);

        /* handshaking lemma check: sum of degrees = 2*E = 12 */
        int sum = 0;
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 5; j++)
                sum += mat1[i][j];
        printf("Sum of all degrees = %d (expected 2*E = 12)\n", sum);
        freeGraph(mat1, 5);
    }
    printf("\n");

    printf("--- Test 2b: Undirected Graph N=5, E=6 (2nd run, should be different) ---\n");
    int **mat2 = createAdjacencyMatrix(5, 6, 0);
    if (mat2 == NULL)
    {
        printf("Error: createAdjacencyMatrix returned NULL\n");
    }
    else
    {
        printMatrix(mat2, 5);
        printDegree(5, mat2, 0);
        int sum = 0;
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 5; j++)
                sum += mat2[i][j];
        printf("Sum of all degrees = %d (expected 2*E = 12)\n", sum);
        freeGraph(mat2, 5);
    }
    printf("\n");

    /* Test 3: directed matrix N=5, E=6 */
    printf("--- Test 3: Directed Graph N=5, E=6 ---\n");
    int **mat3 = createAdjacencyMatrix(5, 6, 1);
    if (mat3 == NULL)
    {
        printf("Error: createAdjacencyMatrix returned NULL\n");
    }
    else
    {
        printMatrix(mat3, 5);
        /* passed directly to printDegree, no copying */
        printDegree(5, mat3, 1);

        int sumIn = 0;
        int sumOut = 0;
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                sumOut += mat3[i][j];
                sumIn += mat3[j][i];
            }
        }
        printf("Sum of in-degrees = %d (expected E = 6)\n", sumIn);
        printf("Sum of out-degrees = %d (expected E = 6)\n", sumOut);
        freeGraph(mat3, 5);
    }
    printf("\n");

    /* Test 4: invalid input */
    printf("--- Test 4: Invalid Input Tests ---\n");
    int **bad1 = createGraph(5, 11); /* max undirected for N=5 is 10 */
    printf("createGraph(5, 11) = %s  (expected NULL, E too large)\n",
           bad1 == NULL ? "NULL" : "not NULL");
    if (bad1 != NULL)
        freeGraph(bad1, 11);

    int **bad2 = createAdjacencyMatrix(5, 20, 0); /* max is 10 */
    printf("createAdjacencyMatrix(5, 20, 0) = %s  (expected NULL)\n",
           bad2 == NULL ? "NULL" : "not NULL");
    if (bad2 != NULL)
        freeGraph(bad2, 5);

    int **bad3 = createAdjacencyMatrix(5, 6, 2); /* Directed must be 0 or 1 */
    printf("createAdjacencyMatrix(5, 6, 2) = %s  (expected NULL, bad Directed)\n",
           bad3 == NULL ? "NULL" : "not NULL");
    if (bad3 != NULL)
        freeGraph(bad3, 5);

    printDegree(5, NULL, 0);
    printf("\nAll tests finished. No crash.\n");

    return 0;
}
