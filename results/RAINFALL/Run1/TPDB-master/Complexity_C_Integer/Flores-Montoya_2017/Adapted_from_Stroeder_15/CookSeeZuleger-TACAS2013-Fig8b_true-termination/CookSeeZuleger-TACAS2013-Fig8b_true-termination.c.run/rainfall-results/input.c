#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int M){
    if (M > 0) {
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1, new_rank2;
        new_rank1 = (x > M) ? 1 : 0;
        new_rank2 = (x > M) ? (x - M) : (M - x);
        // >>> Infill Update Begin <<<
        while (x != M) {
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            if (x > M) {
                x = 0;
            } else {
                x = x + 1;
            }
            // >>> Infill Update End <<<
            new_rank1 = (x > M) ? 1 : 0;
            new_rank2 = (x > M) ? (x - M) : (M - x);
            // >>> Infill Assert <<<
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x != M));
        }
    }
    return 0;
}
