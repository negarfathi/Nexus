#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1;
    int new_rank1 = (i > 5) ? i : (i < -5) ? -i : 0;
    while (i != 0) {
        old_rank1 = new_rank1;
        if (i > 5) {
            i = i+1;
        } else {
            if (i < -5) {
                i = i-1;
            } else {
                i = 0;
            }
        }
        new_rank1 = (i > 5) ? i : (i < -5) ? -i : 0;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i != 0));
    }
    return 0;
}

