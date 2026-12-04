#include <stdio.h>
#include <stdlib.h>
#include "include/types.h"
#include "include/core.h"
#include "include/math_utils.h"

int main()
{
    Constraint2 cons[6] = {
        {3, 2, 18},
        {-1, -1, -5},
        {1, 0, 4},
        {0, 1, 7},
        {-1, 0, 0},
        {0, -1, 0},
    };

    double X1Z = 3;
    double X2Z = 6;
    int length = sizeof(cons) / sizeof(Constraint2);

    printf("%f\n", LP(cons, X1Z, X2Z, length, 1));

    return 0;
}