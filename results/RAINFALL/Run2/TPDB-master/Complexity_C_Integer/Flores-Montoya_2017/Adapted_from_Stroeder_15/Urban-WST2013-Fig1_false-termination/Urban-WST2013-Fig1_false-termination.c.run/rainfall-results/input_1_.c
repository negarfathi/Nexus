#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    int old_rank1;
    int new_rank1 = 10 - x;
    while (x <= 10) {
        old_rank1 = new_rank1;
        if (x > 6) {
            x = x + 2;
        }
        new_rank1 = 10 - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x <= 10));
    }
    return 0;
}

