#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int t){
    t = 0;
    int old_rank1, old_rank2;
    int new_rank1 = i + j;
    int new_rank2 = i * j;
    while (i != 0 && j != 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        t = i;
        i = j;
        j = t;
        new_rank1 = i + j;
        new_rank2 = i * j;

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i != 0 && j != 0));
    }
    return 0;
}

