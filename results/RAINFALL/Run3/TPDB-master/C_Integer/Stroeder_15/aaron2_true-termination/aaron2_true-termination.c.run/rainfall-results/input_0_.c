#include <stdlib.h>

/*
 * Program used in the experimental evaluation of the following papers.
 * 2008ESOP - Chawdhary,Cook,Gulwani,Sagiv,Yang - Ranking Abstractions
 * 2010SAS - Alias,Darte,Feautrier,Gonnord, Multi-dimensional Rankings, Program 
 *           Termination, and Complexity Bounds of Flowchart Programs
 *
 * Date: 2014
 * Author: Caterina Urban
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, tx;
    tx = __VERIFIER_nondet_int();
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x - y + tx;
    while (x >= y && tx >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        if (__VERIFIER_nondet_int() != 0) {
            x = x - 1 - tx;
        } else {
            y = y + 1 + tx;
        }
        // >>> Infill Update End <<<
        new_rank1 = x - y + tx;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= y && tx >= 0));
    }
    return 0;
}


