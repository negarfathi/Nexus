#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int c;
    i = 0;
    c = 0;
    int old_rank1;
    int new_rank1 = 10 - i;
    while (i <= 10) {
        old_rank1 = new_rank1;
        i = i + 1;
        c = c + 1;
        new_rank1 = 10 - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= 10));
    }
    return 0;
}


