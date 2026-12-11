#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "../include/math_utils.h"
#include "../include/types.h"
#define EPSILON 1e-9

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

int isFeasible(double x1, double x2, const Constraint2 *cons, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (cons[i].a * x1 + cons[i].b * x2 > cons[i].c + EPSILON)
            return 0;
    }
    return 1;
}

int isUnbounded(const Constraint2 *cons, OFCs2 OFCs, int length)
{
    for (int i = 0; i < length; i++)
    {
        for (int s = -1; s <= 1; s += 2)
        {
            double d1 = s * cons[i].b;
            double d2 = -s * cons[i].a;

            if (fabs(d1) < EPSILON && fabs(d2) < EPSILON)
                continue;

            int stays = 1;
            for (int j = 0; j < length; j++)
            {
                if (cons[j].a * d1 + cons[j].b * d2 > EPSILON)
                {
                    stays = 0;
                    break;
                }
            }

            if (stays && OFCs.X1Z * d1 + OFCs.X2Z * d2 > EPSILON)
                return 1;
        }
    }
    return 0;
}