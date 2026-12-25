#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int sum,int bound){
    i = 0;
    sum = 0;
    int old_rank1;
    int new_rank1 = bound - i;
    while (i<bound) {
        old_rank1 = new_rank1;
        sum = sum + i;
        i = i + 1;
        new_rank1 = bound - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < bound));
    }
    return 0;
}


