#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int c,int i,int j,int M,int N){
    a = i;
    b = j;
    c = 0;
    int old_rank1;
    int new_rank1 = (M - i) + (N - j);
    while (i<M || j<N) {
        old_rank1 = new_rank1;
        i = i + 1;
        j = j + 1;
        c = c + 1;
        new_rank1 = (M - i) + (N - j);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < M || j < N));
    }
    return 0;
}

