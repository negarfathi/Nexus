#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int p,int q){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = p + q;
    while (q > 0 && p > 0 && p != q) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        if (q < p) {
            q = q - 1;
        } else {
            if (p < q) {
                p = p - 1;
            }
        }
        // >>> Infill Update End <<<
        new_rank1 = p + q;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(q > 0 && p > 0 && p != q));
    }
    return 0;
}


