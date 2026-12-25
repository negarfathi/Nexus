#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    int old_rank1;
    int new_rank1 = (x < y) ? x : y;
    while (y > 0 && x > 0) {
        old_rank1 = new_rank1;
        if (x>y) {
            z = y;
        } else {
            z = x;
        }
        if (__VERIFIER_nondet_int() != 0) {
            y = y+x;
            x = z-1;
            z = y+z;
        } else {
            x = y+x;
            y = z-1;
            z = x+z;
        }
        new_rank1 = (x < y) ? x : y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0 && x > 0));
    }
    return 0;
}


