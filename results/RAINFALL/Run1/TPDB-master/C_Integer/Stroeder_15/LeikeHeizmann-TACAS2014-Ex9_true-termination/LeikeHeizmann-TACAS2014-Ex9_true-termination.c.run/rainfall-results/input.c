#include <stdlib.h>

/*
 * Program from Example 9 of
 * 2014TACAS - Leike, Heizmann - Ranking Templates for Linear Loops
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int p, q;
    q = __VERIFIER_nondet_int();
    p = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = p + q;
    int new_rank2 = (p > q ? p - q : q - p);
    while (q > 0 && p > 0 && p != q) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (q < p) {
            q = q - 1;
        } else {
            if (p < q) {
                p = p - 1;
            }
        }
        new_rank1 = p + q;
        new_rank2 = (p > q ? p - q : q - p);
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(q > 0 && p > 0 && p != q));
    }
    return 0;
}


