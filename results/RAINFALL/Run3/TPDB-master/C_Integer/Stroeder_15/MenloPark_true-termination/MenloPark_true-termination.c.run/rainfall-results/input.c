#include <stdlib.h>

/*
 * Date: 2012-12-14
 * Author: Jan Leike and heizmann@informatik.uni-freiburg.de
 *
 * Has linear ranking function f(x)=x with supporting invariant
 * (y>=100 /\ z=1) \/ (y>=99 /\ z=1).
 * However, there is no linear supporting invariant for this ranking function.
 * 
 * Has a three phase ranking function.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = 100;
    z = 1;
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = x;
    int old_rank2, new_rank2 = y;
    int old_rank3, new_rank3 = (z >= 0 ? z : -z);
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    old_rank3 = new_rank3;
    // >>> Infill Update End <<<
    x = x - y;
    y = y - z;
    z = -z;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(x >= 0));
    new_rank1 = x;
    new_rank2 = y;
    new_rank3 = (z >= 0 ? z : -z);
    return 0;
}
