#include <stdlib.h>

/*
 * Date: 2012-03-19
 * Author: leike@informatik.uni-freiburg.de
 *
 * The loop is equivalent to false,
 * f(x) = 0 is a ranking function.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int old_rank1;
    int new_rank1 = 0;
    while (false) {
        old_rank1 = new_rank1;
        new_rank1 = 0;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(false));
    }
    return 0;
}
