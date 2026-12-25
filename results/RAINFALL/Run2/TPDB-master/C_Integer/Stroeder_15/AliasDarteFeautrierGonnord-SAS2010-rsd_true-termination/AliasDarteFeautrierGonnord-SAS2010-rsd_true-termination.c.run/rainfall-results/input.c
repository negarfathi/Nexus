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
    int r, da, db, temp;
    r = __VERIFIER_nondet_int();
    if (r >= 0) {
        da = 2 * r;
        db = 2 * r;
        int old_rank1;
        int new_rank1 = da - r;
        while (da >= r) {
            old_rank1 = new_rank1;
            if (__VERIFIER_nondet_int() != 0) {
                da = da - 1;
            } else {
                temp = da;
                da = db - 1;
                db = da;
            }
            new_rank1 = da - r;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(da >= r));
        }
    }
    return 0;
}


