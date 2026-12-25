#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();

    int old_rank1;
    int new_rank1 = i;

    while (i > 10) {
        old_rank1 = new_rank1;

        if (i == 25) {
            i = 30;
        }
        if (i <= 30) {
            i = i - 1;
        } else {
            i = 20;
        }

        new_rank1 = i;

        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 10));
    }

    return 0;
}


