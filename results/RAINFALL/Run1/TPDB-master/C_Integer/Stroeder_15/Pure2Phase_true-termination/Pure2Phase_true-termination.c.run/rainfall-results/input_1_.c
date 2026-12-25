#include <stdlib.h>

/*
 * Date: 2014-03-24
 * Author: heizmann@informatik.uni-freiburg.de
 *
 * Simple program that has a 2-phase ranking function but no
 * 2-nested ranking function.
 *
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int y, z;
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (y + 1 > 0) ? (y + 1) : 0;
    int new_rank2 = z;
    // >>> Infill Update Begin <<<
    while (z >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        y = y - 1;
        if (y >= 0) {
            z = __VERIFIER_nondet_int();
        } else {
            z = z - 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = (y + 1 > 0) ? (y + 1) : 0;
        new_rank2 = z;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(z >= 0));
    }
    return 0;
}


