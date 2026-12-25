#include <stdlib.h>

/*
 * Program from Fig.7 of
 * 2013FSE - Nori,Sharma - Termination Proofs from Tests
 *
 * Date: 18.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int a, b, c, i, j, M, N;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    M = __VERIFIER_nondet_int();
    N = __VERIFIER_nondet_int();
    a = i;
    b = j;
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (M - i > 0) ? (M - i) : 0;
    int new_rank2 = (N - j > 0) ? (N - j) : 0;
    while (i<M || j<N) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        i = i + 1;
        j = j + 1;
        c = c + 1;
        // >>> Infill Assert <<<
        new_rank1 = (M - i > 0) ? (M - i) : 0;
        new_rank2 = (N - j > 0) ? (N - j) : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i < M || j < N));
    }
    return 0;
}


