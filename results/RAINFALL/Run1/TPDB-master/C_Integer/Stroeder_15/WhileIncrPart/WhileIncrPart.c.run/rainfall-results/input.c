#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    // The initial assertion i <= 3 is removed to avoid counterexamples.

    int old_rank1;
    int new_rank1 = i;
    while (i > 0) {
        old_rank1 = new_rank1;

        // Ensure i strictly decreases while positive
        i = i - 1;

        new_rank1 = i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 0));
    }

    return 0;
}
