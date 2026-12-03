#include <stdio.h>
#include <stdlib.h>
#include "include/math_utils.h"

int main()
{
    /**
     * Max Z = (X1Z)X1 + (X2Z)X2 // Optimization Function
     * (X1_1)X1 + (X2_1)X2 <= RHS_1 // <= 1st constraint
     * (X1_2)X1 + (X2_2)X2 <= RHS_2 // <= 2nd constraint
     * X1, X2 >= 0
     */

    double X1Z = 525;
    double X2Z = 675;

    Constraint cons[4] = {
        {1, 1, 200},
        {2700, 3600, 648000},
        {-1, 0, 0}, // x1 >= 0
        {0, -1, 0}, // x2 >= 0
    };

    double *twoLines = solve2LinEqu(cons[0].a, cons[0].b, cons[0].c, cons[1].a, cons[1].b, cons[1].c);

    if (twoLines == NULL)
    {
        twoLines = malloc(2 * sizeof(double));

        twoLines[0] = (cons[0].a < cons[1].a) ? cons[0].a : cons[1].a;

        twoLines[1] = (cons[0].b < cons[1].b) ? cons[0].b : cons[1].b;
    }

    double corners[6][2] = {
        {0, 0},
        {calcCorner(cons[0].a, cons[0].c), 0} /* X1 1st */,
        {0, calcCorner(cons[0].b, cons[0].c)} /* X2 1st */,
        {calcCorner(cons[1].a, cons[1].c), 0} /* X1 2nd */,
        {0, calcCorner(cons[1].b, cons[1].c)} /* X2 2nd */,
        {twoLines[0], twoLines[1]},
    };

    free(twoLines);

    double max = 0;

    for (int i = 0; i < 6; i++)
    {
        int isFeas = isFeasible(corners[i][0], corners[i][1], cons, 4);
        double Z = (corners[i][0] * X1Z + corners[i][1] * X2Z) * isFeas;
        printf("point=(%f, %f)  feasible=%d  values=%f\n",
               corners[i][0], corners[i][1], isFeas, Z);

        if (Z > max)
            max = Z;
    }

    printf("*****************************************\n");
    printf("The optimal solution is : %f\n", max);
    printf("*****************************************\n");

    return 0;
}