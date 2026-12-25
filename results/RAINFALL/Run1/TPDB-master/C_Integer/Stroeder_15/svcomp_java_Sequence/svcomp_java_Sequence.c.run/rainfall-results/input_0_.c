#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j;
    int c;
    c = 0;
    i = 0;
    int old_rank1;
    int new_rank1 = 100 - i;
    while (i < 100) {
        old_rank1 = new_rank1;
        c = c + 1;
        i = i + 1;
        new_rank1 = 100 - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 100));
    }
    j = 5;
    while (j < 21) {
        c = c + 1;
        j = j + 3;
    }
    return 0;
}


