#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int n){
    i = n - 1;
    int old_rank1;
    int new_rank1 = i;
    while (i > 1) {
        old_rank1 = new_rank1;
        i = i - 1;
        new_rank1 = i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 1));
    }
    return 0;
}

