#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int tx){
    int old_rank1, new_rank1;
    new_rank1 = x - y;
    while (x >= y && tx >= 0) {
        old_rank1 = new_rank1;
        if (__VERIFIER_nondet_int() != 0) {
            x = x - 1 - tx;
        } else {
            y = y + 1 + tx;
        }
        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= y && tx >= 0));
    }
    return 0;
}
