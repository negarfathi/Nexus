#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1;
    int new_rank1 = (i >= 0 ? i : -i);
    while (i >= -5 && i <= 5) {
        old_rank1 = new_rank1;
        if (i > 0) {
            i = i-1;
        }
        if (i < 0) {
            i = i+1;
        }
        if (i == 0) {
            break;
        }
        new_rank1 = (i >= 0 ? i : -i);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i >= -5 && i <= 5));
    }
    return 0;
}