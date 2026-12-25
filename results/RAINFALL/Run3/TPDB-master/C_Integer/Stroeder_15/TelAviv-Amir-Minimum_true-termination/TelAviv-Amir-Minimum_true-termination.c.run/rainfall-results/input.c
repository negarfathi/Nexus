#include <stdlib.h>

/*
 * Terminating program that has no linear lexicographic ranking function.
 * The program chooses nondeterministically the variable x or y and assigns to
 * it the result of   minimum(x,y)-1
 * The term   minimum(x,y)  is a ranking function for this program.
 *
 * Amir Ben-Amram (TelAviv) showed me this program when we met in Perpignan at
 * SAS 2010.
 *
 * Date: 1.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1, new_rank1 = (x < y) ? x : y;
    while (x > 0 && y > 0) {
        old_rank1 = new_rank1;
        if (__VERIFIER_nondet_int() != 0) {
            if (x<y) {
                y = x - 1;
            } else {
                y = y - 1;
            }
            x = __VERIFIER_nondet_int();
        } else {
            if (x<y) {
                x = x - 1;
            } else {
                x = y - 1;
            }
            y = __VERIFIER_nondet_int();
        }
        new_rank1 = (x < y) ? x : y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && y > 0));
    }
    return 0;
}
