#include <stdlib.h>

/*
 * Date: 2014-06-08
 * Author: leike@informatik.uni-freiburg.de
 *
 *
 * This is Example 1.3 from the test suit used in
 *
 * Termination Proofs for Linear Simple Loops.
 * Hong Yi Chen, Shaked Flur, and Supratik Mukhopadhyay.
 * SAS 2012.
 *
 * The test suite is available at the following URL.
 * https://tigerbytes2.lsu.edu/users/hchen11/lsl/LSL_benchmark.txt
 *
 * Comment: terminating, linear
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, oldx;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1;
    oldx = -2 * x;
    new_rank1 = (x > 1 && -2*x == oldx) ? (-oldx) : 0;
    // >>> Infill Update Begin <<<
    while (x > 1 && -2*x == oldx) {
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        oldx = x;
        x = __VERIFIER_nondet_int();
        new_rank1 = (x > 1 && -2*x == oldx) ? (-oldx) : 0;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1 && -2*x == oldx));
    }
    return 0;
}
