#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    int old_rank1;
    int new_rank1 = (x >= 0) ? x : -x;
    while (x != 0) {
        old_rank1 = new_rank1;
        if (x > 0) {
            x = x - 1;
        } else {
            x = x + 1;
        }
        new_rank1 = (x >= 0) ? x : -x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x != 0));
    }
    return 0;
}


