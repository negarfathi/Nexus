#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int range){
    range = 20;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (range+1)*(range+2)/2 - i;
    while (0 <= i && i <= range) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if (!(0 == i && i == range)) {
            if (i == range) {
                i = 0;
                range = range-1;
            } else {
                i = i+1;
            }
        }
        // >>> Infill Update End <<<
        new_rank1 = (range+1)*(range+2)/2 - i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(0 <= i && i <= range));
    }
    return 0;
}


