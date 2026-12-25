#include <stdlib.h>

/*
 * Date: 2012-02-12
 * Author: leike@informatik.uni-freiburg.de
 *
 * Ranking function: f(x, y, a, b) = x + y;
 * needs the loop invariant a = b.
 * (More diffcult version of Stockholm.)
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int a, b, x, y;
    a = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (a == b) {
        int old_rank1;
        int new_rank1 = (x > y ? x : y);
        while (x >= 0 || y >= 0) {
            old_rank1 = new_rank1;
            x = x + a - b - 1;
            y = y + b - a - 1;
            new_rank1 = (x > y ? x : y);
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0 || y >= 0));
        }
    }
    return 0;
}


