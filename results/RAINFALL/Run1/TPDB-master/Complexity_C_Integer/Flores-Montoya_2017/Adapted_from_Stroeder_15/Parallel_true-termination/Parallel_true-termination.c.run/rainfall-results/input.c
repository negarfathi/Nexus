#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    int old_rank1;
    int new_rank1 = (x >= 0 ? x : 0) + (y >= 0 ? y : 0) + (x >= 0 ? 1 : 0) + (y >= 0 ? 1 : 0);
    while (x >= 0 || y >= 0) {
        old_rank1 = new_rank1;
        if (x >= 0) {
            x = x - 1;
        } else {
            y = y - 1;
        }
        new_rank1 = (x >= 0 ? x : 0) + (y >= 0 ? y : 0) + (x >= 0 ? 1 : 0) + (y >= 0 ? 1 : 0);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0 || y >= 0));
    }
    return 0;
}

