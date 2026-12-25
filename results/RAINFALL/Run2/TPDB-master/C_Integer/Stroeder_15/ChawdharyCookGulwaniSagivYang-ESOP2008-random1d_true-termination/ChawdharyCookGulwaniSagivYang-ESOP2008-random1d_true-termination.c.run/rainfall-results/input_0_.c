#include <stdlib.h>

/*
 * Program used in the experimental evaluation of the following paper.
 * 2008ESOP - Chawdhary,Cook,Gulwani,Sagiv,Yang - Ranking Abstractions
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int a, x, max;
    a = __VERIFIER_nondet_int();
    x = __VERIFIER_nondet_int();
    max = __VERIFIER_nondet_int();
    if (max > 0) {
        a = 0;
        x = 1;
        int old_rank1;
        int new_rank1 = max - x;
        while (x <= max) {
            old_rank1 = new_rank1;
            if (__VERIFIER_nondet_int() != 0) {
                a = a + 1;
            } else {
                a = a - 1;
            }
            x = x + 1;
            new_rank1 = max - x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x <= max));
        }
    }
    return 0;
}


