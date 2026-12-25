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
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (x >= 0 && y >= 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1;
        new_rank1 = (x > y) ? (x - y - 2) : (y - x - 2);
        while (x - y > 2 || y - x > 2) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            if (x < y) {
                x = x + 1;
            } else {
                y = y + 1;
            }
            // >>> Infill Update End <<<
            new_rank1 = (x > y) ? (x - y - 2) : (y - x - 2);
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x - y > 2 || y - x > 2));
        }
    }
    return 0;
}
