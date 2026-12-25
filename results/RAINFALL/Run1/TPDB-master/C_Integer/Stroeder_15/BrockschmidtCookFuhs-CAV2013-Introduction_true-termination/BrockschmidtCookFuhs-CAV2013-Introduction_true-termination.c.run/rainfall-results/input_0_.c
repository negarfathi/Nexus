#include <stdlib.h>

/*
 * Program from the introduction of
 * 2013CAV - Brockschmidt,Cook,Fuhs - Better termination proving through cooperation -draft
 *
 * Date: 12.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = 1;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (x > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        x = x - y;
        y = y + 1;
        new_rank1 = x;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0));
    }
    return 0;
}


