#include <stdlib.h>

/*
 * Program from Figure 9 of
 * 2013ATVA - Heizmann, Hoenicke, Leike, Podelski - Linear Ranking for Linear Lasso Programs
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    if (2*y >= z) {
        int old_rank1;
        int new_rank1 = x;
        while (x >= 0 && z == 1) {
            old_rank1 = new_rank1;
            x = x - 2*y + 1;
            new_rank1 = x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0 && z == 1));
        }
    }
    return 0;
}


