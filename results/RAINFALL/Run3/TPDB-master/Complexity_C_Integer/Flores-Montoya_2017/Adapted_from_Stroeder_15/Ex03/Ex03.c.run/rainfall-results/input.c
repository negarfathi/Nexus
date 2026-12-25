#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int new_rank1 = -i;
    int new_rank2 = (i == -5) ? 1 : 0;
    int new_rank3 = (i == -5) ? 1 : 0;
    int old_rank1, old_rank2, old_rank3;
    while (i < 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        if (i != -5) {
            i = i+1;
        }
        new_rank1 = -i;
        new_rank2 = (i == -5) ? 1 : 0;
        new_rank3 = (i == -5) ? 1 : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(i < 0));
    }
    return 0;
}

