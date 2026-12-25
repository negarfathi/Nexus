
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
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (x > 0 && x < y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = 2*x;
        y = y + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
