#include <stdlib.h>

/*
 * Program from Figure 1 of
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
    int old_rank1, new_rank1 = q + y*(y-3)/2;
    while (q > 0) {
        old_rank1 = new_rank1;
        q = q - y;
        y = y + 1;
        new_rank1 = q + y*(y-3)/2;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(q > 0));
    }
    return 0;
}
