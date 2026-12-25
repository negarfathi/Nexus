#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main(void) {
    int i;
    int up;
    i = __VERIFIER_nondet_int();
    up = 0;

    /* Ranking variables for lexicographic ordering */
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = up;

    while (0 <= i && i <= 10) {
        /* Capture old ranking values */
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        /* Loop body */
        if (i == 10) {
            up = 0;
        }
        if (i == 0) {
            up = 1;
        }
        if (up == 1) {
            i = i + 1;
        } else {
            i = i - 1;
        }

        /* Update ranking values */
        new_rank1 = i;
        new_rank2 = up;

        /* Lexicographic ranking assertion:
           (old_rank1 > new_rank1) ||
           (old_rank1 == new_rank1 && old_rank2 > new_rank2)
           and all ranking components are non‑negative. */
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2))
        //@        && old_rank1 >= 0 && old_rank2 >= 0);

        /* Non‑negativity of new ranking values or loop exit condition */
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(0 <= i && i <= 10));
    }

    return 0;
}
