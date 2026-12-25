#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int q,int y){
    int old_rank1;
    int new_rank1 = q;
    while (q > 0) {
        old_rank1 = new_rank1;
        if (y > 0) {
            q = q - y - 1;
        } else {
            q = q + y - 1;
        }
        new_rank1 = q;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(q > 0));
    }
    return 0;
}

