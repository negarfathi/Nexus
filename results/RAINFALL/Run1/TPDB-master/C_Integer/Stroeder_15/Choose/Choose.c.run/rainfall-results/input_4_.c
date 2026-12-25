#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = 3;

    int old_rank1;
    int new_rank1 = -i;
    while (i >= 3) {
        old_rank1 = new_rank1;

        if (i > 5) {
            i = i+3;
        } else {
            if (i > 10) {
                i = i-2;
            } else {
                i = i+1;
            }
        }

        new_rank1 = -i;

        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i >= 3));
    }

    return 0;
}


