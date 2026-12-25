#include <stdlib.h>

/*
 * Date: 2013-12-20
 * Author: leike@informatik.uni-freiburg.de
 *
 * An example tailored to the parallel ranking template.
 *
 * A ranking function is
 *
 * f(x, y) = max{x, 0} + max{y, 0}.
 *
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = (y > 0 ? y : 0);
    while (x >= 0 || y >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        if (x >= 0) {
            x = x - 1;
        } else {
            y = y - 1;
        }

        new_rank1 = x;
        new_rank2 = (y > 0 ? y : 0);
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(x >= 0 || y >= 0));
    }
    return 0;
}


