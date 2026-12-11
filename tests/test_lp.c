// AI Generated with little guidance from the developer
// tests/test_lp.c
#include <math.h>
#include <stdio.h>
#include "../include/types.h"
#include "../include/core.h"

#define MAX_CONS 8
#define EPS_TEST 1e-6

typedef struct TestCase
{
    const char *name;
    Constraint2 cons[MAX_CONS];
    int length;
    OFCs2 obj;
    int min;
    LPStatus status;
    double value;
} TestCase;

static const TestCase TESTS[] = {
    {"T1 max", {{3, 2, 18}, {-1, -1, -5}, {1, 0, 4}, {0, 1, 7}, {-1, 0, 0}, {0, -1, 0}}, 6, {3, 6}, 0, LP_OPTIMAL, 46},
    {"T1 min", {{3, 2, 18}, {-1, -1, -5}, {1, 0, 4}, {0, 1, 7}, {-1, 0, 0}, {0, -1, 0}}, 6, {3, 6}, 1, LP_OPTIMAL, 18},

    {"T2 max", {{1, 1, 200}, {2700, 3600, 648000}, {-1, 0, 0}, {0, -1, 0}}, 4, {525, 675}, 0, LP_OPTIMAL, 123000},
    {"T2 min", {{1, 1, 200}, {2700, 3600, 648000}, {-1, 0, 0}, {0, -1, 0}}, 4, {525, 675}, 1, LP_OPTIMAL, 0},

    {"T3 max", {{1, 1, 10}, {-1, 0, 0}, {0, -1, 0}}, 3, {2, 1}, 0, LP_OPTIMAL, 20},
    {"T3 min", {{1, 1, 10}, {-1, 0, 0}, {0, -1, 0}}, 3, {2, 1}, 1, LP_OPTIMAL, 0},

    {"T4 max", {{-1, -1, -1}, {1, 1, 4}, {-1, 0, 0}, {0, -1, 0}}, 4, {-1, -1}, 0, LP_OPTIMAL, -1},
    {"T4 min", {{-1, -1, -1}, {1, 1, 4}, {-1, 0, 0}, {0, -1, 0}}, 4, {-1, -1}, 1, LP_OPTIMAL, -4},

    {"T5 max infeasible", {{1, 1, 1}, {-1, -1, -5}, {-1, 0, 0}, {0, -1, 0}}, 4, {1, 1}, 0, LP_INFEASIBLE, 0},
    {"T5 min infeasible", {{1, 1, 1}, {-1, -1, -5}, {-1, 0, 0}, {0, -1, 0}}, 4, {1, 1}, 1, LP_INFEASIBLE, 0},

    {"T6 max infeasible", {{1, 0, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 0, LP_INFEASIBLE, 0},
    {"T6 min infeasible", {{1, 0, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 1, LP_INFEASIBLE, 0},

    {"T7 max infeasible", {{1, 1, 2}, {-1, 1, -3}, {-1, 0, 0}, {0, -1, 0}}, 4, {2, 1}, 0, LP_INFEASIBLE, 0},
    {"T7 min infeasible", {{1, 1, 2}, {-1, 1, -3}, {-1, 0, 0}, {0, -1, 0}}, 4, {2, 1}, 1, LP_INFEASIBLE, 0},

    {"T8 infeasible beats unbounded", {{-1, 0, -5}, {1, 0, 1}, {-1, 0, 0}, {0, -1, 0}}, 4, {0, 1}, 0, LP_INFEASIBLE, 0},

    {"T9 max unbounded", {{-1, -1, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 0, LP_UNBOUNDED, 0},
    {"T9 min", {{-1, -1, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 1, LP_OPTIMAL, 1},

    {"T10 max unbounded", {{-1, 1, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {3, 2}, 0, LP_UNBOUNDED, 0},
    {"T10 min", {{-1, 1, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {3, 2}, 1, LP_OPTIMAL, 3},

    {"T11 max", {{-1, 1, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {-1, 0}, 0, LP_OPTIMAL, -1},
    {"T11 min unbounded", {{-1, 1, -1}, {-1, 0, 0}, {0, -1, 0}}, 3, {-1, 0}, 1, LP_UNBOUNDED, 0},

    {"T12 max unbounded", {{-1, 0, 0}, {0, -1, 0}}, 2, {1, 1}, 0, LP_UNBOUNDED, 0},
    {"T12 min", {{-1, 0, 0}, {0, -1, 0}}, 2, {1, 1}, 1, LP_OPTIMAL, 0},

    {"T13 max unbounded", {{0, 1, 1}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 0, LP_UNBOUNDED, 0},
    {"T13 min", {{0, 1, 1}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 1, LP_OPTIMAL, 0},

    {"T14 max degenerate", {{1, 0, 2}, {0, 1, 2}, {1, 1, 4}, {-1, 0, 0}, {0, -1, 0}}, 5, {1, 1}, 0, LP_OPTIMAL, 4},
    {"T14 min degenerate", {{1, 0, 2}, {0, 1, 2}, {1, 1, 4}, {-1, 0, 0}, {0, -1, 0}}, 5, {1, 1}, 1, LP_OPTIMAL, 0},

    {"T15 max multiple", {{1, 1, 4}, {1, 0, 3}, {0, 1, 3}, {-1, 0, 0}, {0, -1, 0}}, 5, {1, 1}, 0, LP_OPTIMAL, 4},
    {"T15 min multiple", {{1, 1, 4}, {1, 0, 3}, {0, 1, 3}, {-1, 0, 0}, {0, -1, 0}}, 5, {1, 1}, 1, LP_OPTIMAL, 0},

    {"T16 max point", {{1, 1, 0}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 0, LP_OPTIMAL, 0},
    {"T16 min point", {{1, 1, 0}, {-1, 0, 0}, {0, -1, 0}}, 3, {1, 1}, 1, LP_OPTIMAL, 0},

    {"T17 zero row always true", {{1, 1, 10}, {0, 0, 5}, {-1, 0, 0}, {0, -1, 0}}, 4, {2, 1}, 0, LP_OPTIMAL, 20},

    {"T18 zero row always false", {{1, 1, 10}, {0, 0, -5}, {-1, 0, 0}, {0, -1, 0}}, 4, {2, 1}, 0, LP_INFEASIBLE, 0},
};

int main(void)
{
    int total = (int)(sizeof(TESTS) / sizeof(TESTS[0]));
    int failed = 0;

    printf("=============\n");
    for (int i = 0; i < total; i++)
    {
        const TestCase *t = &TESTS[i];

        Constraint2 cons[MAX_CONS];
        for (int k = 0; k < t->length; k++)
            cons[k] = t->cons[k];

        LPResult r = LP(cons, t->obj, t->length, t->min);

        int ok = ((r.status == t->status) &&
                  (t->status != LP_OPTIMAL || fabs(r.value - t->value) < EPS_TEST));

        if (!ok)
        {
            printf("FAIL %-20s got status=%d value=%f | expected status=%d value=%f\n",
                   t->name, r.status, r.value, t->status, t->value);
            failed++;
        }
    }

    printf("%d/%d passed\n", total - failed, total);
    printf("=============\n");
    return failed != 0;
}