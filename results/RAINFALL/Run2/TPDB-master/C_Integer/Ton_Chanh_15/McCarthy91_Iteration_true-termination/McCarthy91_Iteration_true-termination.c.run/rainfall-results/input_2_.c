#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, n;
    c = 1;
    n = __VERIFIER_nondet_int();
    int old_rank1, old_rank2;
    int new_rank1 = c;
    int new_rank2 = n;
    while (c > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (n > 100) {
            n = n - 10;
            c = c - 1;
        } else {
            n = n + 11;
            c = c + 1;
        }
        new_rank1 = c;
        new_rank2 = n;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(c > 0));
    }
    return 0;
}


