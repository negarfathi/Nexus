#include <stdlib.h>

/*
 * Date: 2012-02-18
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y, oldx;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1, old_rank2;
    int new_rank1 = x + y;
    int new_rank2 = x;
    while (x >= 0 && y >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        oldx = x;
        x = y - 1;
        y = oldx - 1;
        new_rank1 = x + y;
        new_rank2 = x;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0 && y >= 0));
    }
    return 0;
}


