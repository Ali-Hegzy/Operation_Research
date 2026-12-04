#ifndef CORE_H
#define CORE_H
#include "types.h"

typedef enum { LP_OPTIMAL, LP_INFEASIBLE, LP_UNBOUNDED } LPStatus;

typedef struct LPResult{
    LPStatus status;
    double value;
    double x1, x2;
} LPResult;

/**
 * @brief A function to calculate the optimal solution of 2 variables in Linear programming (LP)
 * 
 * @param cons the constraints of 2 variables
 * @param X1Z the coefficent of X1 in Optimization Function
 * @param X2Z the coefficent of X2 in Optimization Function
 * @param min if 0 it will calculate the maximum else it will calculate the minimum
 * 
 * @return the status, the value and the optiaml points
 */
LPResult LP(Constraint2 *cons, double X1Z, double X2Z, int length, int min);

#endif