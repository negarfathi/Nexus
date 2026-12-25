#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    int old_rank1;
    int new_rank1 = z - x;
    while (x >= 0 && x <= z) {
        old_rank1 = new_rank1;
        x = 2*x + y;
        y = y + 1;
        new_rank1 = z - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0 && x <= z));
    }
    return 0;
}

