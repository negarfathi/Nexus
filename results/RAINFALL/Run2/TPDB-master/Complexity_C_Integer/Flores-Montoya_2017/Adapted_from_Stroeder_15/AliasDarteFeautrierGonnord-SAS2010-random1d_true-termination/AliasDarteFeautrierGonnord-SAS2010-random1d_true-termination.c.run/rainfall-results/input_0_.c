#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int x,int max){
    if (max > 0) {
        a = 0;
        x = 1;
        int old_rank1;
        int new_rank1 = max - x + 1;
        old_rank1 = new_rank1;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x <= max));
        while (x <= max) {
            old_rank1 = new_rank1;
            if (__VERIFIER_nondet_int() != 0) {
                a = a + 1;
            } else {
                a = a - 1;
            }
            x = x + 1;
            new_rank1 = max - x + 1;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x <= max));
        }
    }
    return 0;
}


