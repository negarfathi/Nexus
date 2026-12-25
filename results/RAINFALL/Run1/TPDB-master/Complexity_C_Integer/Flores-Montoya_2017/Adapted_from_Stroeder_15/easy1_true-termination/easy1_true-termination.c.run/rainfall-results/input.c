#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    x = 0;
    y = 100;
    int old_rank1;
    int new_rank1 = 40 - x;
    while (x < 40) {
        old_rank1 = new_rank1;
        if (z == 0) {
            x = x + 1;
        } else {
            x = x + 2;
        }
        new_rank1 = 40 - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x < 40));
    }
    return 0;
}


