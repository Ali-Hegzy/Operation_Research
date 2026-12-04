#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "../include/math_utils.h"
#define EPSILON 0.00001

/**
 * A simple function that solve this form
 * X1 + X2 >= 4
 * by assume the inquailty is X1 + X2 = 4
 * then X1 equal Zero so the point equal (0, (4/X2 coefficient))
 * and the same thing with X2
 */
double calcCorner(double coefficient, double RHS)
{
    if (coefficient == 0)
        return 0;

    return RHS / coefficient;
}

int solve2LinEqu(double a1, double b1, double c1, double a2, double b2, double c2, double *x1, double *x2)
{
    // Edge cases
    double det = a1 * b2 - b1 * a2;
    if (fabs(det) < EPSILON)
    {
        return 0;
    }

    if (a2 == 0)
    {
        *x2 = c2 / b2;
        *x1 = (c1 - (b1 * *x2)) / a1;

        return 1;
    }

    if (a1 == 0)
    {
        *x2 = c1 / b1;
        *x1 = (c2 - (b2 * *x2)) / a2;

        return 1;
    }

    // Edit the second equ
    double editor = a1 / a2;
    a2 *= editor;
    b2 *= editor;
    c2 *= editor;

    // Subtract the two equations
    double tx1 = a1 - a2;
    double tx2 = b1 - b2;
    double tco = c1 - c2;

    // Find the final values
    tx2 = tco / tx2;
    tx1 = (c1 - (b1 * tx2)) / a1;

    *x1 = tx1;
    *x2 = tx2;

    return 1;
}

int isFeasible(double x1, double x2, Constraint2 *cons, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (cons[i].a * x1 + cons[i].b * x2 > cons[i].c + EPSILON)
            return 0;
    }
    return 1;
}