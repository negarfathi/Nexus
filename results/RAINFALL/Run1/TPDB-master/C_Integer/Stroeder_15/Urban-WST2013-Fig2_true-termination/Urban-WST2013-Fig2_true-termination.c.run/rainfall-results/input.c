#include <stdlib.h>

/*
 * Program from Fig.1 of
 * 2013WST - Urban - Piecewise-Defined Ranking Functions
 *
 * Date: 12.12.2012
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x1;
    int x2;
    x1 = __VERIFIER_nondet_int();
    x2 = __VERIFIER_nondet_int();
    int old_rank1, new_rank1;
    new_rank1 = 10 - x1;
    while (x1 <= 10) {
        old_rank1 = new_rank1;
        x2 = 10;
        while (x2 > 1) {
            x2 = x2 -1;
        }
        x1 = x1 + 1;
        new_rank1 = 10 - x1;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x1 <= 10));
    }
    return 0;
}
