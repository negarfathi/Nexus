#include <stdlib.h>

/*
 * Program from Ex.2.3 of
 * 2010LMCS - Ben-Amram - Size-Change Termination, Monotonicity Constraints and Ranking Functions
 *
 * Date: 12.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();

    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = z;
    int new_rank2 = y;
    // >>> Infill Define <<<
    while (x > 0 && y > 0 && z > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update Begin <<<
        if (y > x) {
            y = z;
            x = __VERIFIER_nondet_int();
            z = x - 1;
        } else {
            z = z - 1;
            x = __VERIFIER_nondet_int();
            y = x - 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = z;
        new_rank2 = y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(x > 0 && y > 0 && z > 0));
        // >>> Infill Assert <<<
    }
    return 0;
}


