#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int y,int z){
    int old_rank1, old_rank2;
    int new_rank1 = (y+1 > 0) ? (y+1) : 0;
    int new_rank2 = z;
    while (z >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        y = y - 1;
        if (y >= 0) {
            z = __VERIFIER_nondet_int();
        } else {
            z = z - 1;
        }
        new_rank1 = (y+1 > 0) ? (y+1) : 0;
        new_rank2 = z;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(z >= 0));
    }
    return 0;
}


