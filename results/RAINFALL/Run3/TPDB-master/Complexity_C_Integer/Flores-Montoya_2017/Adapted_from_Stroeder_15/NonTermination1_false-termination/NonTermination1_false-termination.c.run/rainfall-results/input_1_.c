#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    int old_rank1;
    int new_rank1 = x;
    while (x > 1) {
        old_rank1 = new_rank1;
        x = 2*x;
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1));
    }
    return 0;
}

