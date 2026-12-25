#include <stdlib.h>

//#terminating
/*
 * Program from Fig.7b of
 * 2013TACAS - Cook,See,Zuleger - Ramsey vs. Lexicographic Termination Proving
 *
 * Date: 9.6.2013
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
    int old_rank1, old_rank2, old_rank3;
    int new_rank1 = y;
    int new_rank2 = z;
    int new_rank3 = x;
    // >>> Infill Define <<<
    while (x>0 && y>0 && z>0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        // >>> Infill Update Begin <<<
        if (__VERIFIER_nondet_int() != 0) {
            x = x - 1;
        } else {
            if (__VERIFIER_nondet_int() != 0) {
                y = y - 1;
                z = __VERIFIER_nondet_int();
            } else {
                z = z - 1;
                x = __VERIFIER_nondet_int();
            }
        }
        // >>> Infill Update End <<<
        new_rank1 = y;
        new_rank2 = z;
        new_rank3 = x;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(x>0 && y>0 && z>0));
        // >>> Infill Assert <<<
    }
    return 0;
}


