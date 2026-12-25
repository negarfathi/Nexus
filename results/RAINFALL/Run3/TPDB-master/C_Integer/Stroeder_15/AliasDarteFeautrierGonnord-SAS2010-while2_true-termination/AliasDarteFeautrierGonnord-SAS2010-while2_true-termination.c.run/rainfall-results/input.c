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
    N = __VERIFIER_nondet_int();
    i = N;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = i;
    while (i > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        j = N;
        while (j > 0) {
            j = j - 1;
        }
        i = i - 1;
        // >>> Infill Update End <<<
        new_rank1 = i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 0));
    }
    return 0;
}
