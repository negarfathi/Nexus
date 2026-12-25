#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int c;
    i = 0;
    c = 0;
    int old_rank1;
    int new_rank1 = 20 - i;
    while (i < 20) {
        old_rank1 = new_rank1;
        i = i + 1;
        if (i <= 10) {
        } else {
            c = c + 1;
        }
        new_rank1 = 20 - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 20));
    }
    return 0;
}


