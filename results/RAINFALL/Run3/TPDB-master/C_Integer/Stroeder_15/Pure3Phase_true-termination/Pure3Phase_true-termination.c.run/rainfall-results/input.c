#include <stdlib.h>

/*
 * Date: 2014-06-29
 * Author: leike@informatik.uni-freiburg.de
 *
 * This program has the following 3-phase ranking function:
 * f_0(x, y, z) = z
 * f_1(x, y, z) = y
 * f_2(x, y, z) = x
 *
 * The program does not have a nested ranking function.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    int old_rank1, old_rank2, old_rank3;
    int new_rank1 = z;
    int new_rank2 = y;
    int new_rank3 = x;
    while (x >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        if (__VERIFIER_nondet_int() != 0) {
            x = x + y;
        } else {
            x = x + z;
        }
        y = y + z;
        z = z - 1;
        new_rank1 = z;
        new_rank2 = y;
        new_rank3 = x;
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) ||
        //         (old_rank1 <= 0 && old_rank2 >= 0 && old_rank2 > new_rank2) ||
        //         (old_rank1 <= 0 && old_rank2 <= 0 && old_rank3 >= 0 && old_rank3 > new_rank3));
        //@ assert((new_rank1 >= 0) || !(x >= 0));
        //@ assert((new_rank2 >= 0) || !(x >= 0));
        //@ assert((new_rank3 >= 0) || !(x >= 0));
    }
    return 0;
}
