#include <stdio.h>
#include <stdlib.h>
#include "../include/types.h"
#include "../include/math_utils.h"
#include "../include/core.h"

double LP(Constraint2 *cons, double X1Z, double X2Z, int length, int min)
{
    double result = 0;
    int first = 0;
    for (int i = 0; i < length; i++)
    {
        for (int j = i + 1; j < length; j++)
        {
            double x1, x2;
            int state = solve2LinEqu(cons[i].a, cons[i].b, cons[i].c, cons[j].a, cons[j].b, cons[j].c, &x1, &x2);
            if (state == 0)
            {
                continue; // parallel lines
            }
            if (!isFeasible(x1, x2, cons, length))
            {
                continue; // Out of area
            }

            double Z = X1Z * x1 + X2Z * x2;

            // Min or Max
            if (min)
            {
                if (!first || Z < result)
                {
                    first = 1;
                    result = Z;
                }
            }
            else
            {
                if (!first || Z > result)
                {
                    first = 1;
                    result = Z;
                }
            }
        }
    }

    return result;
}