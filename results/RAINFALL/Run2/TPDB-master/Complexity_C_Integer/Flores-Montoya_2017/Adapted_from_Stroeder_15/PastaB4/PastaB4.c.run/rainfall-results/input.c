#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int t){
    int old_rank1, new_rank1, old_rank2, new_rank2;
    new_rank1 = x - y;
    new_rank2 = 0;
    while (x > y) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        t = x;
        x = y;
        y = t;
        new_rank1 = x - y;
        new_rank2 = 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > y));
    }
    return 0;
}
