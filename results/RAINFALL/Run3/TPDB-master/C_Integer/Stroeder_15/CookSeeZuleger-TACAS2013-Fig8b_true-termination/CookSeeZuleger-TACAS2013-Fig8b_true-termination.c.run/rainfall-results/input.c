#include <stdlib.h>

/*
 * Program depicted in Fig.8b of
 * 2013TACAS - Cook,See,Zuleger - Ramsey vs. Lexicographic Termination Proving
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, M;
    x = __VERIFIER_nondet_int();
    M = __VERIFIER_nondet_int();
    if (M > 0) {
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = (x > M) ? 1 : 0;
        int new_rank2 = (x <= M) ? M - x : 0;
        while (x != M) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            // >>> Infill Update End <<<
            if (x > M) {
                x = 0;
            } else {
                x = x + 1;
            }
            new_rank1 = (x > M) ? 1 : 0;
            new_rank2 = (x <= M) ? M - x : 0;
            // >>> Infill Assert <<<
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x != M));
        }
    }
    return 0;
}


