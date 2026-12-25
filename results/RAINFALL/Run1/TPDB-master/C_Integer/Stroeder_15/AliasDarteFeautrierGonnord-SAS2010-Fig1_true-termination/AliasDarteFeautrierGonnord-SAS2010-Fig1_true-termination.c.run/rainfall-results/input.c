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
    int x, y, m;
    y = 0;
    m = __VERIFIER_nondet_int();
    x = m;
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = y;
    while (x >= 0 && y >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (__VERIFIER_nondet_int() != 0) {
            while (y <= m && __VERIFIER_nondet_int() != 0) {
                y = y + 1;
            }
            x = x - 1;
        }
        y = y - 1;
        new_rank1 = x;
        new_rank2 = y;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(x >= 0 && y >= 0));
    }
    return 0;
}
