#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x - y*y;
    int new_rank2 = -x - y*y - y;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = x + y;
        y = (-2)*y - 1;
        // >>> Infill Update Begin <<<
        new_rank1 = x - y*y;
        new_rank2 = -x - y*y - y;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
    }
    return 0;
}
