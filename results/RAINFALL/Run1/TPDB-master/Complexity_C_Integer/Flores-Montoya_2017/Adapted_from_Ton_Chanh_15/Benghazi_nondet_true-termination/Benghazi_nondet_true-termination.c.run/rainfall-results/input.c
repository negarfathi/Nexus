#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    // >>> Infill Define <<<
    int old_rank1, old_rank2, old_rank3;
    int new_rank1 = x;
    int new_rank2 = d1;
    int new_rank3 = d2;
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(d1 >= 0 && d2 >= 0);
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(x >= 0));
        // >>> Infill Update Begin <<<
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        new_rank1 = x;
        new_rank2 = d1;
        new_rank3 = d2;
        // >>> Infill Update End <<<
    }
    return 0;
}
