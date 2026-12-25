#include <stdlib.h>

/*
 * Program from Example 7 of
 * 2014TACAS - Leike, Heizmann - Ranking Templates for Linear Loops
 * 
 * In the conference version of this paper, the authors claimed that this
 * lasso program does not have a multiphase ranking function. However, this
 * lasso program has the following 2-phase ranking function.
 *     f_0(x, y) = 2q + z
 *     f_1(x, y) = q
 * The authors thank Samir Genaim for pointing out this error in their paper.
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int q, z;
    q = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 2*q + z;
    int new_rank2 = q;
    while (q > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        q = q + z - 1;
        z = -z;
        new_rank1 = 2*q + z;
        new_rank2 = q;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(q > 0));
        // >>> Infill Assert <<<
    }
    return 0;
}


