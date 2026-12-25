#include <stdlib.h>

/*
 * Program used in the experimental evaluation of the following paper.
 * 2010SAS - Alias,Darte,Feautrier,Gonnord, Multi-dimensional Rankings, Program Termination, and Complexity Bounds of Flowchart Programs
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int m, n, v1, v2;
    n = __VERIFIER_nondet_int();
    m = __VERIFIER_nondet_int();
    if (n >= 0 && m > 0) {
        v1 = n;
        v2 = 0;
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = v1;
        int new_rank2 = v2;
        while (v1 > 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            // >>> Infill Update End <<<
            if (v2 < m) {
                v2 = v2 + 1;
                v1 = v1 - 1;
            } else {
                v2 = 0;
            }
            new_rank1 = v1;
            new_rank2 = v2;
            // >>> Infill Assert <<<
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(v1 > 0));
        }
    }
    return 0;
}


