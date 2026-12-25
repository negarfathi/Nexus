#include <stdlib.h>

/*
 * Date: 2013-12-20
 * Author: leike@informatik.uni-freiburg.de
 *
 * A ranking function is
 *
 * f1(x, y) = max{x, 0} + max{y, 0}
 * f2(x, y) = (x >= 0 ? 1 : 0) + (y >= 0 ? 1 : 0)
 *
 * The pair (f1, f2) decreases lexicographically in each loop iteration
 * and remains non‑negative.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();

    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (x > 0 ? x : 0) + (y > 0 ? y : 0);
    int new_rank2 = (x >= 0 ? 1 : 0) + (y >= 0 ? 1 : 0);

    while (x >= 0 || y >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (x >= 0) {
            x = x - 1;
        } else {
            y = y - 1;
        }
        new_rank1 = (x > 0 ? x : 0) + (y > 0 ? y : 0);
        new_rank2 = (x >= 0 ? 1 : 0) + (y >= 0 ? 1 : 0);
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0 || y >= 0));
    }
    return 0;
}


