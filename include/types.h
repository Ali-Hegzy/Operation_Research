#ifndef TYPES_H
#define TYPES_H

/**
 * By default the constraint2 is in this shape
 * aX1 + bX2 <= c
 * to reverse the inequailty multibly by -1
 * -aX1 - bX2 >= -c
 */
typedef struct Constraint2
{
    double a, b, c;
} Constraint2;

typedef enum
{
    LP_OPTIMAL,
    LP_INFEASIBLE,
    LP_UNBOUNDED
} LPStatus;

typedef struct LPResult
{
    LPStatus status;
    double value;
    double x1, x2;
} LPResult;

typedef struct OFCs2
{
    double X1Z;
    double X2Z;
} OFCs2;

typedef enum
{
    PERPENDICULAR,
    PARALLEL,
    ANGLE
} LineStatus;

#endif