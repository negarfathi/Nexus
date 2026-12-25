#include <stdlib.h>

/*
 * Program used in the experimental evaluation of the following paper.
 * 2008ESOP - Chawdhary,Cook,Gulwani,Sagiv,Yang - Ranking Abstractions
 *
 * Date: 2014
 * Author: Caterina Urban
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j, an, bn;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    an = __VERIFIER_nondet_int();
    bn = __VERIFIER_nondet_int();

    // Ranking variables
    int old_rank1, old_rank2;
    int new_rank1 = (an - i > 0) ? (an - i) : 0;
    int new_rank2 = (bn - j > 0) ? (bn - j) : 0;

    while ((an >= i && bn >= j) || (an >= i && bn <= j) || (an <= i && bn >= j)) {
        // Save old ranking
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        // Loop body
        if (an >= i && bn >= j) {
            if (__VERIFIER_nondet_int() != 0) {
                j = j + 1;
            } else {
                i = i + 1;
            }
        } else {
            if (an >= i && bn <= j) {
                i = i + 1;
            } else {
                if (an <= i && bn >= j) {
                    j = j + 1;
                }
            }
        }

        // Update ranking
        new_rank1 = (an - i > 0) ? (an - i) : 0;
        new_rank2 = (bn - j > 0) ? (bn - j) : 0;

        // Lexicographic ranking assertion
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !((an >= i && bn >= j) || (an >= i && bn <= j) || (an <= i && bn >= j)));
    }
    return 0;
}


