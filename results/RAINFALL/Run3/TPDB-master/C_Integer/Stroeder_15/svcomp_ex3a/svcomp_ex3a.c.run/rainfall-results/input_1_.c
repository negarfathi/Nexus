#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, x;
    x = __VERIFIER_nondet_int();
    c = 0;
    int old_rank1;
    int new_rank1 = 100 - x;
    while ((x > 1) && (x < 100)) {
        old_rank1 = new_rank1;

        x = x*x;
        c = c + 1;

        new_rank1 = 100 - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1 && x < 100));
    }
    return 0;
}


