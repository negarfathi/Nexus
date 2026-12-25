#include <stdlib.h>

/*
 * Date: 2011-12-11
 * Author: heizmann@informatik.uni-freiburg.de
 *
 * Ranking function: f(x, y) = x
 * provided with the supporting invariant y >= 1.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (y >= 1) {
        int old_rank1;
        int new_rank1 = x;
        while (x >= 0) {
            old_rank1 = new_rank1;
            x = x - y;
            new_rank1 = x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
        }
    }
    return 0;
}


