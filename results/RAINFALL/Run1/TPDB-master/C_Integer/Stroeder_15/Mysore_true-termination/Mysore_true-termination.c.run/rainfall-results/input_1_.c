#include <stdlib.h>

/*
 * Date: 2012-02-18
 * Author: leike@informatik.uni-freiburg.de
 *
 * Ranking function: f(x, c) = x + c;
 * needs the for the lower bound to be able to depend on c.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int c, x;
    x = __VERIFIER_nondet_int();
    c = __VERIFIER_nondet_int();
    if (c >= 2) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x + c;
        // >>> Infill Update Begin <<<
        while (x + c >= 0) {
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            x = x - c;
            c = c + 1;
            new_rank1 = x + c;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x + c >= 0));
        }
    }
    return 0;
}


