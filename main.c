#include <stdio.h>
#include <stdlib.h>
#include "include/types.h"
#include "include/core.h"
#include "include/math_utils.h"

int main()
{
    Constraint2 cons[4] = {
        {1, 1, 200},
        {2700, 3600, 648000},
        {-1, 0, 0},
        {0, -1, 0},
    };

    double X1Z = 525;
    double X2Z = 675;
    int length = sizeof(cons) / sizeof(Constraint2);

    LPResult result = LP(cons, X1Z, X2Z, length, 0);

    if (result.status == LP_OPTIMAL)
    {
        printf("Optimal Solution: %f | x1: %f | x2: %f\n", result.value, result.x1, result.x2);
    }
    else if (result.status == LP_INFEASIBLE)
    {
        printf("Infeasible\n");
    }
    else if (result.status == LP_UNBOUNDED)
    {
        printf("Unbounded\n");
    }

    return 0;
}