#include <stdlib.h>

/*
 * Date: 2014-06-08
 * Author: leike@informatik.uni-freiburg.de
 *
 *
 * This is Example 2.11 from the test suit used in
 *
 * Termination Proofs for Linear Simple Loops.
 * Hong Yi Chen, Shaked Flur, and Supratik Mukhopadhyay.
 * SAS 2012.
 *
 * The test suite is available at the following URL.
 * https://tigerbytes2.lsu.edu/users/hchen11/lsl/LSL_benchmark.txt
 *
 * Comment: non-terminating (for x=9,y=7)
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, oldx;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1, old_rank2;
    int new_rank1 = 4*x - 5*y;
    int new_rank2 = x;
    while (4*x - 5*y > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        oldx = x;
        x = 2*oldx + 4*y;
        y = 4*oldx;
        new_rank1 = 4*x - 5*y;
        new_rank2 = x;
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(4*x - 5*y > 0));
    }
    return 0;
}


