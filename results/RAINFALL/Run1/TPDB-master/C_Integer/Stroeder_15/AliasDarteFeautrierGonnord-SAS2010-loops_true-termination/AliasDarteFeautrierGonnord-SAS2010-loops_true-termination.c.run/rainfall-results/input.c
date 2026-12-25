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
    int x, y, n;
    n = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    x = n;
    if (x >= 0) {
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = x;
        int new_rank2 = x - y;
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            // >>> Infill Update End <<<
            y = 1;
            if (y < x) {
                while (y < x) {
                    y = 2*y;
                }
            }
            x = x - 1;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
            //@ assert(old_rank2 > new_rank2 || !(y < x));
            //@ assert(new_rank2 >= 0 || !(y < x));
            // Update ranking variables for next iteration
            new_rank1 = x;
            new_rank2 = x - y;
        }
    }
    return 0;
}
