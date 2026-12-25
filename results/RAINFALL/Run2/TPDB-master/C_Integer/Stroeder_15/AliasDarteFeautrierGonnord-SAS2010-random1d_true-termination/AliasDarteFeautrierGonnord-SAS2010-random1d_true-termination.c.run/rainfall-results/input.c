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
    int a, x, max;
    max = __VERIFIER_nondet_int();
    if (max > 0) {
        a = 0;
        x = 1;
        // >>> Infill Define <<<
        int old_rank1, new_rank1 = max - x;
        while (x <= max) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            if (__VERIFIER_nondet_int() != 0) {
                a = a + 1;
            } else {
                a = a - 1;
            }
            x = x + 1;
            // >>> Infill Update End <<<
            new_rank1 = max - x;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x <= max));
        }
    }
    return 0;
}
