#include <stdlib.h>

/*
 * Program from Fig.1a of
 * 2014VMCAI - Massé - Policy Iteration-Based Conditional Termination and Ranking Functions
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int a, b;
    a = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    int old_rank1, old_rank2;
    int new_rank1 = a;
    int new_rank2 = (b >= 0) ? 1 : 0;
    while (a >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        a = a + b;
        if (b >= 0) {
            b = -b - 1;
        } else {
            b = -b;
        }
        new_rank1 = a;
        new_rank2 = (b >= 0) ? 1 : 0;
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0;
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a >= 0));
    }
    return 0;
}
