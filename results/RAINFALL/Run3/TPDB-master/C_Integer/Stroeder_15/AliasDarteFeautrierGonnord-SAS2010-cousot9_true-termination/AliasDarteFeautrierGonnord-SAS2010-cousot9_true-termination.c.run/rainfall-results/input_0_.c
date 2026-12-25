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
    int i, j, N;
    j = __VERIFIER_nondet_int();
    N = __VERIFIER_nondet_int();
    i = N;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = j;
    while (i > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (j > 0) {
            j = j - 1;
        } else {
            j = N;
            i = i - 1;
        }
        new_rank1 = i;
        new_rank2 = j;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i > 0));
    }
    return 0;
}


