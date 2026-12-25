#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(){
    int old_rank1;
    int new_rank1 = 0;
    while (0) {
        old_rank1 = new_rank1;
        new_rank1 = 0;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(0));
    }
    return 0;
}

