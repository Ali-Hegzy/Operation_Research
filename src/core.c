#include <stdio.h>
#include <stdlib.h>
#include "../include/types.h"
#include "../include/math_utils.h"
#include "../include/core.h"

LPResult LP(Constraint2 *cons, double X1Z, double X2Z, int length, int min)
{
    double value = 0;
    int found = 0;
    double rx1, rx2;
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
                if (!found || Z < value)
                {
                    found = 1;
                    value = Z;
                    rx1 = x1;
                    rx2 = x2;
                }
            }
            else
            {
                if (!found || Z > value)
                {
                    found = 1;
                    value = Z;
                    rx1 = x1;
                    rx2 = x2;
                }
            }
        }
    }

    LPResult finalRes;

    finalRes.status = LP_OPTIMAL;
    if (found == 0)
    {
        finalRes.status = LP_INFEASIBLE;
    }
    else if (0) // UNBOUNDED does not working
    {
        finalRes.status = LP_UNBOUNDED;
    }

    finalRes.value = value;
    finalRes.x1 = rx1;
    finalRes.x2 = rx2;

    return finalRes;
}