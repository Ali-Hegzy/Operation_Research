#include <stdio.h>

int calcCorner(int coefficient, int RHS)
{
    // if (coefficient == 0) return; // Will be fixe later

    return RHS / coefficient;
}

int main()
{
    int vars[5];
    /**
     * Max Z = (vars[0])X1 + (vars[1]X2) // Optimization Function
     * (vars[2])X1 + (vars[3])X2 >= (vars[4]) // <= 1st constraint
     * X1, X2 >= 0
     */

    printf("Enter the coefficient of X1 in Z: ");
    scanf("%d", &vars[0]);

    printf("======\n");

    printf("Enter the coefficient of X2 in Z: ");
    scanf("%d", &vars[1]);

    printf("======\n");

    printf("Enter the coefficient of X1 in 1st constraint: ");
    scanf("%d", &vars[2]);

    printf("======\n");

    printf("Enter the coefficient of X2 in 1st constraint: ");
    scanf("%d", &vars[3]);

    printf("======\n");

    printf("Enter the value of RHS in 1st constraint: ");
    scanf("%d", &vars[4]);

    printf("======\n");

    int corners[3] = {0, calcCorner(vars[3], vars[4]) /* X2 value */, calcCorner(vars[2], vars[4]) /* X1 value */};

    int firstVal = corners[2] * vars[0];
    int secondVal = corners[1] * vars[1];
    int values[3] = {0, firstVal, secondVal};

    int max = 0;

    for (int i = 1; i < 3; i++)
    {
        if (values[i] > max)
            max = values[i];
    }

    printf("The optimal solution is : %d\n", max);

    return 0;
}