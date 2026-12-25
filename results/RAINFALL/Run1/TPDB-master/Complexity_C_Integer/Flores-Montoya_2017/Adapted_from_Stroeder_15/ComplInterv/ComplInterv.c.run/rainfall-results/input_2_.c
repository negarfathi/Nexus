#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = i*i - 9;
    while (i*i > 9) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        if (i < 0) {
            i = i-1;
        } else {
            i = i+1;
        }
        // >>> Infill Update End <<<
        new_rank1 = i*i - 9;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i*i > 9));
    }
    return 0;
}


