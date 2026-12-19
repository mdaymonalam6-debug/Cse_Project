/*
   CSE106 Project - numberTheory.h
   Student ID: 2026-02-60-507
   This header file declares the number theory functions.
   I wrote the actual code in numberTheory.c file.
*/

#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>

/* Purpose: finds the greatest common divisor of a and b using Euclidean algorithm.
   Parameters: a, b (long long)
   Returns: GCD value as long long. GCD(0,0) returns 0.
   Input limits: 0 <= a, b <= 10^18
*/
long long GCD(long long a, long long b);

/* Purpose: checks whether a number is prime or not.
   Parameters: n (long long)
   Returns: true if n is prime, otherwise false.
   Input limits: 0 <= n <= 10^12. For n < 2 it returns false.
*/
bool isPrime(long long n);

/* Purpose: calculates nPr, number of permutations of r items from n.
   Parameters: n, r (int)
   Returns: nPr value as long long.
            Returns 0 if r > n.
            Returns -1 if n or r is negative, or n > 20.
   Input limits: 0 <= r <= n <= 20
*/
long long nPr(int n, int r);

/* Purpose: calculates nCr, number of combinations of r items from n.
   Parameters: n, r (int)
   Returns: nCr value as long long.
            Returns 0 if r > n.
            Returns -1 if n or r is negative, or n > 60.
   Input limits: 0 <= r <= n <= 60
*/
long long nCr(int n, int r);

#endif
