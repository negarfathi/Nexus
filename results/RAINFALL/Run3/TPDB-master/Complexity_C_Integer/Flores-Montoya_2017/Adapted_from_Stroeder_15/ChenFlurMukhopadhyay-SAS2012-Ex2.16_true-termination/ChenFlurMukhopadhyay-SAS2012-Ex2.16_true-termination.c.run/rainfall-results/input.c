#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    int old_rank1, new_rank1 = y;
    while (x > 0) {
        old_rank1 = new_rank1;
        x = y;
        y = y - 1;
        new_rank1 = y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0));
    }
    return 0;
}