#include <stdio.h>
#include <stdlib.h>
#include "include/types.h"
#include "include/core.h"
#include "include/math_utils.h"

int main()
{
    Constraint2 cons[7] = {
        {4, 8, 64},
        {5, 5, 50},
        {-1, 0, 0},
        {0, -1, 0},
        {15, 8, 120},
        {1, 0, 7},
        {0, 1, 7},
    };

    int length = sizeof(cons) / sizeof(Constraint2);

    printf("%f\n", LP(cons, 9, 12, length));

    return 0;
}