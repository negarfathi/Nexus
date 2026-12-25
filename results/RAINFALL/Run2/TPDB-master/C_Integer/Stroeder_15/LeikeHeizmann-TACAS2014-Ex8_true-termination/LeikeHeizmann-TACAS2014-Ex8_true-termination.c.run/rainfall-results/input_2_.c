#include <stdlib.h>

/*
 * Program from Example 8 of
 * 2014TACAS - Leike, Heizmann - Ranking Templates for Linear Loops
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int q, y;
    q = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1, old_rank2;
    int new_rank1 = (y > 0) ? 1 : 0;
    int new_rank2 = q;
    while (q > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (y > 0) {
            y = 0;
            q = __VERIFIER_nondet_int();
        } else {
            y = y - 1;
            q = q - 1;
        }
        new_rank1 = (y > 0) ? 1 : 0;
        new_rank2 = q;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(q > 0));
    }
    return 0;
}


