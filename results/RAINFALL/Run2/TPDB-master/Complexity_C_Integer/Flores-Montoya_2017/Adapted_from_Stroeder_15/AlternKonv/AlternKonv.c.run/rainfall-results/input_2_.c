#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (i>=0?i:-i) + (i>0?1:0);
    while (i != 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // body
        if (i < 0) {
            i = i+2;
            if (i < 0) {
                i = i*(-1);
            }
        } else {
            i = i-2;
            if (i > 0) {
                i = i*(-1);
            }
        }
        // >>> Infill Update End <<<
        new_rank1 = (i>=0?i:-i) + (i>0?1:0);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i != 0));
    }
    return 0;
}


