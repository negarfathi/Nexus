#include <stdlib.h>

/*
 * Date: 2014-06-08
 * Author: leike@informatik.uni-freiburg.de
 *
 *
 * This is Example 2.7 from the test suit used in
 *
 * Termination Proofs for Linear Simple Loops.
 * Hong Yi Chen, Shaked Flur, and Supratik Mukhopadhyay.
 * SAS 2012.
 *
 * The test suite is available at the following URL.
 * https://tigerbytes2.lsu.edu/users/hchen11/lsl/LSL_benchmark.txt
 *
 * Comment: terminating, non-linear
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = (x > 0 && x < y) ? ((x == 1) ? (y - x + 1) : (y - x)) : 0;
    while (x > 0 && x < y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        x = 2*x;
        y = y + 1;
        // >>> Infill Update End <<<
        new_rank1 = (x > 0 && x < y) ? ((x == 1) ? (y - x + 1) : (y - x)) : 0;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x < y));
    }
    return 0;
}
