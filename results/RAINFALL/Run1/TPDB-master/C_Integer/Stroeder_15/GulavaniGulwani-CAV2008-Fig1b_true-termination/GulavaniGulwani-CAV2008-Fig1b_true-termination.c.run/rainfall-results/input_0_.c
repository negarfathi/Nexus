#include <stdlib.h>

/*
 * Program from Fig.1b of
 * 2008CAV - Gulavani,Gulwani - A Numerical Abstract Domain Based on Expression Abstraction and Max Operator with Application in Timing Analysis
 *
 * Date: 2014
 * Author: Caterina Urban
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, i, n, m;
    x = __VERIFIER_nondet_int();
    i = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    m = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = n - x;
    while (x < n) {
        old_rank1 = new_rank1;
        i = i + 1;
        x = x + 1;
        new_rank1 = n - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x < n));
    }
    while (x < m) {
        i = i + 1;
        x = x + 1;
    }
    return 0;
}


