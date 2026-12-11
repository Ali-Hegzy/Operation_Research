#ifndef MATH_UTILS
#define MATH_UTILS
#include "types.h"

int solve2LinEqu(double a1, double b1, double c1, double a2, double b2, double c2, double *x1, double *x2);

/**
 * @brief A simple function that solve this form
 * X1 + X2 >= 4
 * by assume the inquailty is X1 + X2 = 4
 * then X1 equal Zero so the point equal (0, (4/X2 coefficient))
 * and the same thing with X2
 */
double calcCorner(double coefficient, double RHS);

int isFeasible(double x1, double x2, const Constraint2 *cons, int n);

int isUnbounded(const Constraint2 *cons, OFCs2 OFCs, int length);
#endif