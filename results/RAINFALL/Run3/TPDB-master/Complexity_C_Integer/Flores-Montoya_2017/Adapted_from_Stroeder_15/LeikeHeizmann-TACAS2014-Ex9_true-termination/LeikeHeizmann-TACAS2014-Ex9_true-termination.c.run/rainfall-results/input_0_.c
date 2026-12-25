#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int p,int q){
    int old_rank1, old_rank2;
    int new_rank1 = p;
    int new_rank2 = q;
    while (q > 0 && p > 0 && p != q) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (q < p) {
            q = q - 1;
        } else {
            if (p < q) {
                p = p - 1;
            }
        }
        new_rank1 = p;
        new_rank2 = q;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(q > 0 && p > 0 && p != q));
    }
    return 0;
}

