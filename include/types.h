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

#endif