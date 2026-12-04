#ifndef MATH_UTILS
#define MATH_UTILS
#include "types.h"

int solve2LinEqu(double a1, double b1, double c1, double a2, double b2, double c2, double *x1, double *x2);

double calcCorner(double coefficient, double RHS);

int isFeasible(double x1, double x2, Constraint2 *cons, int n);
#endif