#include <stdlib.h>

/*
 * Date: 2013-07-10
 * Author: heizmann@informatik.uni-freiburg.de
 *
 * Ranking function: f(x) = x
 *
 */

extern int __VERIFIER_nondet_int(void);

int main ()
{
    int x, b;
    x = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    while (b != 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        b = __VERIFIER_nondet_int();
        x = x - 1;
        if (x >= 0) {
            b = 1;
        } else {
            b = 0;
        }
        // >>> Infill Update End <<<
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(b != 0));
    }
    return 0;
}


