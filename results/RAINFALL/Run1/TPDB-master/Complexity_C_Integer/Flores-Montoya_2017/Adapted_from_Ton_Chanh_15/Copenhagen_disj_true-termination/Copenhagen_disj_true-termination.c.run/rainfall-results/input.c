#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx){
    int old_rank1, new_rank1;
    new_rank1 = (x > y) ? x : y;
    while (x >= 0 || y >= 0) {
        old_rank1 = new_rank1;
        oldx = x;
        x = y - 1;
        y = oldx - 1;
        new_rank1 = (x > y) ? x : y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0 || y >= 0));
    }
    return 0;
}