#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1;
    int new_rank1 = (i < 0) ? -i : i;
    while (i != 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        if (i > -5 && i < 5) {
            if (i < 0) {
                i = i+1;
            }
            if (i > 0) {
                i = i-1;
            }
        }             
        // >>> Infill Update End <<<
        new_rank1 = (i < 0) ? -i : i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i != 0));
    }
    return 0;
}

