#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2, old_rank3, old_rank4;
    int new_rank1 = (x >= 0) ? x : 0;
    int new_rank2 = (y >= 0) ? y : 0;
    int new_rank3 = (x >= 0) ? 1 : 0;
    int new_rank4 = (y >= 0) ? 1 : 0;
    while (x >= 0 || y >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        old_rank4 = new_rank4;
        // >>> Infill Update End <<<
        if (x >= 0) {
            x = x - 1;
        } else {
            y = y - 1;
        }
        new_rank1 = (x >= 0) ? x : 0;
        new_rank2 = (y >= 0) ? y : 0;
        new_rank3 = (x >= 0) ? 1 : 0;
        new_rank4 = (y >= 0) ? 1 : 0;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 == new_rank3 && old_rank4 > new_rank4)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0 && old_rank4 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0 && new_rank4 >= 0) || !(x >= 0 || y >= 0));
    }
    return 0;
}

