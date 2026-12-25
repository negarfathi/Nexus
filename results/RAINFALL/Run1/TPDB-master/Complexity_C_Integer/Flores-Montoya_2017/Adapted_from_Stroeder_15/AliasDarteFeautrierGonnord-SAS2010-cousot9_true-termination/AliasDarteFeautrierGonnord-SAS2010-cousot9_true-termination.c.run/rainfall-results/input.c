#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int N){
    i = N;
    int old_rank1, new_rank1;
    new_rank1 = i * (N + 1) + (j > 0 ? j : 0);
    while (i > 0) {
        old_rank1 = new_rank1;
        if (j > 0) {
            j = j - 1;
        } else {
            j = N;
            i = i - 1;
        }
        new_rank1 = i * (N + 1) + (j > 0 ? j : 0);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 0));
    }
    return 0;
}