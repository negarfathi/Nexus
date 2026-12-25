#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    x = 12;
    y = 0;
    int old_rank1;
    int new_rank1 = z;
    while (z > 0) {
        old_rank1 = new_rank1;
        x = x + 1;
        y = y - 1;
        z = z - 1;
        new_rank1 = z;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(z > 0));
    }
    return 0;
}


