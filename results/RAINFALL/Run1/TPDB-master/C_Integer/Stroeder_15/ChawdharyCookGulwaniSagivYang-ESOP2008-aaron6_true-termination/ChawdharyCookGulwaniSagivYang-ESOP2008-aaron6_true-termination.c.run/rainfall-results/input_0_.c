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
    int x, tx, y, ty, n;
    x = __VERIFIER_nondet_int();
    tx = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    ty = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    if (x + y >= 0) {
        int old_rank1;
        int new_rank1 = n - (2 * tx + ty);
        while (x <= n && x >= 2 * tx + y && y >= ty + 1 && x >= tx + 1) {
            old_rank1 = new_rank1;
            if (__VERIFIER_nondet_int() != 0) {
                tx = x;
                ty = y;
                x = __VERIFIER_nondet_int();
                y = __VERIFIER_nondet_int();
            } else {
                tx = x;
                x = __VERIFIER_nondet_int();
            }
            new_rank1 = n - (2 * tx + ty);
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x <= n && x >= 2 * tx + y && y >= ty + 1 && x >= tx + 1));
        }
    }   
    return 0;
}


