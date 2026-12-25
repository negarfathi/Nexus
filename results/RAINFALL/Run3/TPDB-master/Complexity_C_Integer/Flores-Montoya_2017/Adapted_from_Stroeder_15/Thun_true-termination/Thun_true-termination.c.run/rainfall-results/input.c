#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 3*x + y;
    int new_rank2 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    x = x + y;
    y = (-2)*y - 1;
    // >>> Infill Assert <<<
    new_rank1 = 3*x + y;
    new_rank2 = x;
    //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
    //@ assert((new_rank2 >= 0) || !(x >= 0));
    // >>> Infill End <<<
    return 0;
}
