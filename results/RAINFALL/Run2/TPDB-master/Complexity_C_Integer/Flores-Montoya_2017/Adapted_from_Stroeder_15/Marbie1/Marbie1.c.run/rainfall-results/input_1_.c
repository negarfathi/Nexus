#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1;
    int new_rank1 = i - 2;
    while (i > 2) {
        old_rank1 = new_rank1;
        i = i+1;
        new_rank1 = i - 2;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 2));
    }
    return 0;
}

