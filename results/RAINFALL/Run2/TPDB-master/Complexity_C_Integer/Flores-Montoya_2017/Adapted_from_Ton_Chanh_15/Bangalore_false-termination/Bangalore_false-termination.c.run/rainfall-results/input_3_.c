#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (y < 1) {
        int old_rank1;
        int new_rank1 = x;
        while (x >= 0) {
            old_rank1 = new_rank1;
            x = x - y;
            new_rank1 = x;
            /* Counterexample: y = 0, x = 0 leads to an infinite loop
               and violates the ranking assertion. */
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
        }
    }
    return 0;
}

