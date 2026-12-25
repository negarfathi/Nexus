#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int c,int i,int j,int M,int N){
    a = i;
    b = j;
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (M - i) > 0 ? (M - i) : 0;
    int new_rank2 = (N - j) > 0 ? (N - j) : 0;
    while (i<M || j<N) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        i = i + 1;
        j = j + 1;
        c = c + 1;
        new_rank1 = (M - i) > 0 ? (M - i) : 0;
        new_rank2 = (N - j) > 0 ? (N - j) : 0;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < M || j < N));
    }
    return 0;
}

