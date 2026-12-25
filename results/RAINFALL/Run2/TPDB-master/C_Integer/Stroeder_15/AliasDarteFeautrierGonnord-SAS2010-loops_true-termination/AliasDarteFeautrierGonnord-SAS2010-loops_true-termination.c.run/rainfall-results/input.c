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
        int old_rank1;
        int new_rank1 = x;
        while (x >= 0) {
            old_rank1 = new_rank1;
            y = 1;
            if (y < x) {
                while (y < x) {
                    y = 2*y;
                }
            }
            x = x - 1;
            new_rank1 = x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
        }
    }
    return 0;
}
