#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int N){
    i = N;
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = N;
    while (i > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        j = N;
        while (j > 0) {
            j = j - 1;
        }
        i = i - 1;
        new_rank1 = i;
        new_rank2 = j;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i > 0));
    }
    return 0;
}
