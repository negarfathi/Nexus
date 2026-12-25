#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1, old_rank2;
    int new_rank1 = 10 - i;
    int new_rank2 = (i == 3) ? 1 : 0;
    while (i < 10) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (i != 3) {
            i = i + 1;
        }
        new_rank1 = 10 - i;
        new_rank2 = (i == 3) ? 1 : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < 10));
    }
    return 0;
}

