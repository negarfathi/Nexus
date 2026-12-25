#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int K,int x){
    int old_rank1;
    int new_rank1 = (x > K) ? x - K : K - x;
    while (x != K) {
        old_rank1 = new_rank1;
        if (x > K) {
            x = x - 1;
        } else {
            x = x + 1;
        }
        new_rank1 = (x > K) ? x - K : K - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x != K));
    }
    return 0;
}


