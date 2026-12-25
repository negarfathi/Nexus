#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    if (x > __VERIFIER_nondet_int()) {
        int old_rank1;
        int new_rank1 = (x > 0) ? x : 0;
        while (x != 0) {
            old_rank1 = new_rank1;
            x = x - 1;
            new_rank1 = (x > 0) ? x : 0;
            //@ assert((x > 0) ? (old_rank1 > new_rank1 && old_rank1 >= 0) : true);
            //@ assert(new_rank1 >= 0 || !(x != 0));
        }
    }
    return 0;
}
