#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();

    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = (i == 5) ? 0 : 1;

    while (i > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        if (i != 5) {
            i = i - 1;
        }

        new_rank1 = i;
        new_rank2 = (i == 5) ? 0 : 1;

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i > 0));
    }

    return 0;
}


