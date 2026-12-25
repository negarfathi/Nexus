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
    x = 12;
    y = 0;
    z = __VERIFIER_nondet_int();
    int old_rank1, new_rank1 = z;
    while (z > 0) {
        old_rank1 = new_rank1;
        x = x + 1;
        y = y - 1;
        z = z - 1;
        new_rank1 = z;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(z > 0));
    }
    return 0;
}
