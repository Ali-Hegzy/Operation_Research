#ifndef MATH_UTILS
#define MATH_UTILS

typedef struct Constraint
{
    double a, b, c;
} Constraint;

double* solve2LinEqu(double x1_1, double x2_1, double co_1, double x1_2, double x2_2, double co_2);

double calcCorner(double coefficient, double RHS);

int isFeasible(double x1, double x2, Constraint *cons, int n);
#endif