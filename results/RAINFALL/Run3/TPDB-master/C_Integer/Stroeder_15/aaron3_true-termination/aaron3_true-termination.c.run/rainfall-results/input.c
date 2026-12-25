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
    int x, y, z, tx;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    tx = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = z;
    int new_rank2 = -y;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while (x >= y && x <= tx + z) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (__VERIFIER_nondet_int() != 0) {
            z = z - 1;
            tx = x;
            x = __VERIFIER_nondet_int();
        } else {
            y = y + 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = z;
        new_rank2 = -y;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= y && x <= tx + z));
        // >>> Infill Assert <<<
    }
    return 0;
}
