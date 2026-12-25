#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int non_linear12(int x1, int x2, int x3, int x4) {
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = x4;
    // >>> Infill Define <<<
    int old_rank2, new_rank2 = x4;
    while(x4 > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if(__VERIFIER_nondet_int()) {
            int x1_ = x1;
            int x2_ = x2;
            x1 = 3*x1_ + 2*x2_ + x3*x3;
            x2 = -5*x1_ -3*x2_;
            x4 = x4 - 1;
        } else {
            int x1_ = x1;
            int x2_ = x2;
            x1 = 3*x1_ + 2*x2_ + x3*x3;
            x2 = -5*x1_ -3*x2_;
            x4 = x4 - 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = x4;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x4 > 0));
    }
    x4 = x1;
    while(x4 > 0) {
        // >>> Infill Update Begin <<<
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x4 = x4 - 1;
        // >>> Infill Update End <<<
        new_rank2 = x4;
        //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
        //@ assert(new_rank2 >= 0 || !(x4 > 0));
    }
    return 0;
}
