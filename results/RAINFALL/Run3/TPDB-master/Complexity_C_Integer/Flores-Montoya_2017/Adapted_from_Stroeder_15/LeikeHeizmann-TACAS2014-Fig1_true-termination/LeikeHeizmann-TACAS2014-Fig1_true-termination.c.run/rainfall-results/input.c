#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int q,int y){
    int old_rank1, new_rank1 = q + (y*y - 3*y)/2;
    while (q > 0) {
        old_rank1 = new_rank1;
        q = q - y;
        y = y + 1;
        new_rank1 = q + (y*y - 3*y)/2;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(q > 0));
    }
    return 0;
}