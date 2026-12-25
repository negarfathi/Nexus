#include <stdlib.h>

/*
 * Date: 08.10.2013
 * Author: leike@informatik.uni-freiburg.de
 *
 * An example tailored to the piecewise ranking template.
 *
 * A ranking function is
 *
 * f(p, q) = min(p, q).
 *
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int p, q;
    q = __VERIFIER_nondet_int();
    p = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (p < q ? p : q);
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    if (q < p) {
        q = q - 1;
        p = __VERIFIER_nondet_int();
    } else if (p < q) {
        p = p - 1;
        q = __VERIFIER_nondet_int();
    }
    // >>> Infill Assert <<<
    new_rank1 = (p < q ? p : q);
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(q > 0 && p > 0 && p != q));
    // >>> Infill Assert <<<
    while (q > 0 && p > 0 && p != q) {
        // The loop body is already handled above
    }
    return 0;
}
