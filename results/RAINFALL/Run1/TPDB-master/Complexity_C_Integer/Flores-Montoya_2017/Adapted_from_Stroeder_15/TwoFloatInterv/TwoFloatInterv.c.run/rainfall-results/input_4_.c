#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = (i < 20) ? 1 : 0;
    while (i > 0 && i < 50) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (i < 20) {
            i = i-1;
        }
        if (i > 10) {
            i = i+1;
        }
        if (30 <= i && i <= 40) {
            i = i-1;
        }
        new_rank1 = i;
        new_rank2 = (i < 20) ? 1 : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i > 0 && i < 50));
    }
    return 0;
}

