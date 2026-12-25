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
    int i, x, n, b, t;
    i = __VERIFIER_nondet_int();
    x = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    if (b >= 1) {
        t = 1;
    } else {
        t = -1;
    }
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n - x;
    while (x <= n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if (b >= 1) {
            x = x + t;
        } else {
            x = x - t;
        }
        new_rank1 = n - x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x <= n));
    }
    return 0;
}


