#ifndef MATH_UTILS
#define MATH_UTILS
#include "types.h"

int solve2LinEqu(double a1, double b1, double c1, double a2, double b2, double c2, double *x1, double *x2);

int isFeasible(double x1, double x2, const Constraint2 *cons, int n);

int isUnbounded(const Constraint2 *cons, OFCs2 OFCs, int length);

void get2points(PointXY *points, const Constraint2 *constraint, int length);
#endif