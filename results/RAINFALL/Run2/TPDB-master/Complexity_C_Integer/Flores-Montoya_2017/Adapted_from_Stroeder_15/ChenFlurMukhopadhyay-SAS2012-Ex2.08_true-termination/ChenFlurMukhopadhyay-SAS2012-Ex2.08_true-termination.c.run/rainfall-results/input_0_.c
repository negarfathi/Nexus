#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    int old_rank1, old_rank2;
    int new_rank1 = -y;
    int new_rank2 = x + y*(y-1)/2;
    while (x > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        x = x - 2*y;
        y = y + 1;
        new_rank1 = -y;
        new_rank2 = x + y*(y-1)/2;
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(x > 0));
    }
    return 0;
}

