#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int y1,int y2){
    if (y1 >= 0 && y2 >= 0) {
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = y1;
        int new_rank2 = y2;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        while (y1 != y2) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            // >>> Infill Update End <<<
            if (y1 > y2) {
                y1 = y1 - y2;
            } else {
                y2 = y2 - y1;
            }
            // >>> Infill Update End <<<
            new_rank1 = y1;
            new_rank2 = y2;
            // >>> Infill Assert <<<
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y1 != y2));
        }
    }
    return 0;
}


