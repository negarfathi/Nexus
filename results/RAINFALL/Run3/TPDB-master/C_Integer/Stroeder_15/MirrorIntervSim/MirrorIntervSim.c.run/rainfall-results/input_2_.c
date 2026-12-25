#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    //@ assert(i >= 0);

    int old_rank1;
    int new_rank1 = i;

    while (i != 0) {
        old_rank1 = new_rank1;

        if (-5 <= i && i <= 35) {
            if (i < 0) {
                i = -5;
            } else {
                if (i > 30) {
                    i = 35;
                } else {
                    i = i - 1;
                }
            }
        } else {
            i = 0;
        }

        new_rank1 = i;

        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i != 0));
    }

    return 0;
}


