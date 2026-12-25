#include <stdlib.h>

/*
 * Program from Figure 6 of
 * 2013ATVA - Heizmann, Hoenicke, Leike, Podelski - Linear Ranking for Linear Lasso Programs
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = x;
    while (x >= 0 && y >= 1) {
        old_rank1 = new_rank1;
        x = x - y;
        y = __VERIFIER_nondet_int();
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0 && y >= 1));
    }
    return 0;
}


