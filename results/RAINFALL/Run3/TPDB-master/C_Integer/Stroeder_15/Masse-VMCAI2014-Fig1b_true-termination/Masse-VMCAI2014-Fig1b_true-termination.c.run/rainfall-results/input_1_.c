#include <stdlib.h>

/*
 * Program from Fig.1b of
 * 2014VMCAI - Massé - Policy Iteration-Based Conditional Termination and Ranking Functions
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
	int x;
    x = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = 100 - x;
    while (x <= 100) {
        old_rank1 = new_rank1;
        if (__VERIFIER_nondet_int() != 0) {
            x = -2*x + 2;
        } else {
            x = -3*x - 2;
        }
        new_rank1 = 100 - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x <= 100));
    }
    return 0;
}


