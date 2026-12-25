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
    int x, y, z;
    x = 0;
    y = 100;
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = 40 - x;
    while (x < 40) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if (z == 0) {
            x = x + 1;
        } else {
            x = x + 2;
        }
        new_rank1 = 40 - x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x < 40));
    }
    return 0;
}


