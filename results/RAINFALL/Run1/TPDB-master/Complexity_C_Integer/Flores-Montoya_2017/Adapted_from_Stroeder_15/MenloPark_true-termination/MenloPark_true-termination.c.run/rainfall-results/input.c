#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    y = 100;
    z = 1;
    int old_rank1, new_rank1;
    new_rank1 = x;
    while (x >= 0) {
        old_rank1 = new_rank1;
        x = x - y;
        y = y - z;
        z = -z;
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    return 0;
}