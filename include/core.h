#ifndef CORE_H
#define CORE_H
#include "types.h"

/**
 * @brief A function to calculate the optimal solution of 2 variables in Linear programming (LP)
 *
 * @param cons the constraints of 2 variables
 * @param OFCs Optimization Function coefficients
 * @param min if 0 it will calculate the maximum else it will calculate the minimum
 *
 * @return the status, the value and the optiaml points
 */
LPResult LP(const Constraint2 *cons, OFCs2 OFCs, int length, int min);

#endif