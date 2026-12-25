
/*
 * Date: 2014-06-08
 * Author: leike@informatik.uni-freiburg.de
 *
 * This is Example 3.2 from the test suit used in
 *
 * Termination Proofs for Linear Simple Loops.
 * Hong Yi Chen, Shaked Flur, and Supratik Mukhopadhyay.
 * SAS 2012.
 *
 * Comment: non-terminating (for x>0, y>=0, z>=0)
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + y;
        y = y + z;
        // >>> Infill Assert <<<
    }
    return 0;
}
