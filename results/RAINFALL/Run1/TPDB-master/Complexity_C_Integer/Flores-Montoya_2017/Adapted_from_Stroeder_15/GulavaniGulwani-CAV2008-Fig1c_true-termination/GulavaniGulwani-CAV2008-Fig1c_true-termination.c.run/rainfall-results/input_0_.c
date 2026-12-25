#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int i,int n){
    int old_rank1;
    int new_rank1 = n - x;
    while (x < n) {
        old_rank1 = new_rank1;
        i = i + 1;
        x = x + 1;
        new_rank1 = n - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x < n));
    }
    return 0;
}

