/*
   CSE106 Project - numberTheory.c
   Student ID: 2026-02-60-507
   Here I implemented all functions declared in numberTheory.h
*/

#include "numberTheory.h"

/* small helper function for nCr, only used inside this file.
   It finds gcd of two positive numbers using loop.
   I kept it static so user does not see this function.
*/
static long long smallGCD(long long x, long long y)
{
    while (y != 0)
    {
        long long temp = x % y;
        x = y;
        y = temp;
    }
    return x;
}

/* GCD using Euclidean algorithm.
   Idea: GCD(a,b) = GCD(b, a%b). When remainder becomes 0, the other
   number is the answer. This works because any common divisor of a and b
   also divides a%b, so the gcd does not change in each step.
*/
long long GCD(long long a, long long b)
{
    /* handling negative just in case, limits say 0 to 10^18 */
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;

    if (a == 0 && b == 0)
        return 0;

    while (b != 0)
    {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

/* isPrime: first checked 2, then even numbers, then odd divisors.
   I am only checking upto sqrt(n). Because if n = p*q and p > sqrt(n),
   then q < sqrt(n) will be found. So checking upto sqrt is enough.
   For n = 10^12, sqrt is 10^6, so loop runs about 500000 times. Fast enough.
*/
bool isPrime(long long n)
{
    if (n < 2)
        return false;
    if (n == 2)
        return true;
    if (n % 2 == 0)
        return false;

    for (long long i = 3; i * i <= n; i += 2)
    {
        if (n % i == 0)
            return false;
    }
    return true;
}

/* nPr = n * (n-1) * (n-2) * ... for r times.
   Example nPr(5,2) = 5*4 = 20.
   For n=20,r=20 answer is 20! which still fits in long long.
*/
long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > 20)
        return -1;
    if (r > n)
        return 0;

    long long result = 1;
    for (int i = 0; i < r; i++)
    {
        result = result * (n - i);
    }
    return result;
}

/* nCr: I use the formula C(n,r) = C(n, n-r) to make r smaller.
   Then I multiply and divide step by step.
   Before multiplying I cancel common factors using smallGCD, otherwise
   intermediate value can overflow for n=60.
   Example: if I first calculate 60! it will overflow long long.
   So step-by-step cancel method is safe, final answer fits in long long.
*/
long long nCr(int n, int r)
{
    if (n < 0 || r < 0 || n > 60)
        return -1;
    if (r > n)
        return 0;

    if (r > n - r)
        r = n - r;

    long long result = 1;

    for (int i = 1; i <= r; i++)
    {
        long long numerator = n - r + i;
        long long denominator = i;

        /* cancel numerator and denominator */
        long long g = smallGCD(numerator, denominator);
        numerator = numerator / g;
        denominator = denominator / g;

        /* cancel result and denominator */
        g = smallGCD(result, denominator);
        result = result / g;
        denominator = denominator / g;

        result = result * numerator;
        /* after these two cancels denominator should become 1 */
    }
    return result;
}
