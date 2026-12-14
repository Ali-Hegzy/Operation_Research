#include <stdio.h>
#include <stdlib.h>
#include "include/types.h"
#include "include/core.h"
#include "include/math_utils.h"
#include "include/gui.h"

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv; 

    // Constraint2 cons[6] = {
    //     {3, 2, 18},
    //     {-1, -1, -5},
    //     {1, 0, 4},
    //     {0, 1, 7},
    //     {-1, 0, 0},
    //     {0, -1, 0},
    // };

    // OFCs2 OFCs = {3, 6};
    // int length = sizeof(cons) / sizeof(Constraint2);

    // LPResult result = LP(cons, OFCs, length, 0);

    // if (result.status == LP_OPTIMAL)
    // {
    //     printf("Optimal Solution: %f | x1: %f | x2: %f\n", result.value, result.x1, result.x2);
    // }
    // else if (result.status == LP_INFEASIBLE)
    // {
    //     printf("Infeasible\n");
    // }
    // else if (result.status == LP_UNBOUNDED)
    // {
    //     printf("Unbounded\n");
    // }

    Graph(10, 50, 50, 30);

    return 0;
}