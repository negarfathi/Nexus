#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1;
    int new_rank1 = 255 - i;
    while (i < 255) {
        old_rank1 = new_rank1;
        if (__VERIFIER_nondet_int() != 0) {
            i = i + 1;
        } else {
            i = i + 2;
        }
        new_rank1 = 255 - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 255));
    }
    return 0;
}


