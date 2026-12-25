#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int up;
    i = __VERIFIER_nondet_int();
    up = 0;

    /* The loop below never terminates: i oscillates between 0 and 10
       while up toggles between 0 and 1.  Consequently, no ranking
       function can prove termination.  The following ranking function
       is therefore not valid for this program. */
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = up;

    while (0 <= i && i <= 10) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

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

        new_rank1 = i;
        new_rank2 = up;

        /* The following assertion would fail on the counterexample
           where i goes from 0 to 1 and up goes from 0 to 1. */
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(0 <= i && i <= 10));
    }

    return 0;
}


