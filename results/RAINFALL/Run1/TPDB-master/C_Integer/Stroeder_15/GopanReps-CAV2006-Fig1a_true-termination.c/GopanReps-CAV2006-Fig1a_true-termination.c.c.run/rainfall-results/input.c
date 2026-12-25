#include <stdlib.h>

/*
 * Program from Fig.1a of
 * 2006CAV - Gopan,Reps - Lookahead Widening
 *
 * Date: 2014-06-22
 * Author: Caterina Urban, Matthias Heizmann
 *
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = 0;
    y = 0;
    int old_rank1, old_rank2;
    int new_rank1 = (x <= 50) ? (51 - x) : 0;
    int new_rank2 = y;
    while (y >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (x <= 50) {
            y = y + 1;
        } else {
            y = y - 1;
        }
        x = x + 1;
        new_rank1 = (x <= 50) ? (51 - x) : 0;
        new_rank2 = y;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y >= 0));
    }
    return 0;
}


