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

double *solve2LinEqu(double x1_1, double x2_1, double co_1, double x1_2, double x2_2, double co_2)
{
    // Edge cases
    double det = x1_1 * x2_2 - x2_1 * x1_2;
    if (fabs(det) < EPSILON)
    {
        return NULL;
    }

    double *result = malloc(2 * sizeof(double));
    if (result == NULL)
    {
        return NULL;
    }

    if (x1_2 == 0)
    {
        double x2 = co_2 / x2_2;
        double x1 = (co_1 - (x2_1 * x2)) / x1_1;

        result[0] = x1;
        result[1] = x2;

        return result;
    }

    if (x1_1 == 0)
    {
        double x2 = co_1 / x2_1;
        double x1 = (co_2 - (x2_2 * x2)) / x1_2;

        result[0] = x1;
        result[1] = x2;

        return result;
    }

    // Edit the second equ
    double editor = x1_1 / x1_2;
    x1_2 *= editor;
    x2_2 *= editor;
    co_2 *= editor;

    // Subtract the two equations
    double tx1 = x1_1 - x1_2;
    double tx2 = x2_1 - x2_2;
    double tco = co_1 - co_2;

    // Find the final values
    tx2 = tco / tx2;
    tx1 = (co_1 - (x2_1 * tx2)) / x1_1;

    result[0] = tx1;
    result[1] = tx2;

    return result;
}

int isFeasible(double x1, double x2, Constraint *cons, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (cons[i].a * x1 + cons[i].b * x2 > cons[i].c + EPSILON)
            return 0;
    }
    return 1;
}