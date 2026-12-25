#include <stdlib.h>

/*
 * Program used in the experimental evaluation of the following paper.
 * 2008ESOP - Chawdhary,Cook,Gulwani,Sagiv,Yang - Ranking Abstractions
 *
 * Date: 2014
 * Author: Caterina Urban
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = x - y + (z + 1) * (z + 1);
    while (x >= y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if (__VERIFIER_nondet_int() != 0) {
            x = x + 1;
            y = y + x;
        } else {
            x = x - z;
            y = y + (z * z);
            z = z - 1;
        }
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= y));
    }
    return 0;
}
