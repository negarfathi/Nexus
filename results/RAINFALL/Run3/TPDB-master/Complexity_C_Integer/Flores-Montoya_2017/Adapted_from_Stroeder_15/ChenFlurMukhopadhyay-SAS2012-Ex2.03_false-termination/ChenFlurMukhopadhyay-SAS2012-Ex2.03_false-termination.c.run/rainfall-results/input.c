#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x - (y >= 0 ? y : -y); // rank1 = x - |y|
    int new_rank2 = (y >= 0 ? y : -y);     // rank2 = |y|
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    x = x + y;
    y = -2*y;
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0));
    // Update ranking variables for next iteration
    new_rank1 = x - (y >= 0 ? y : -y);
    new_rank2 = (y >= 0 ? y : -y);
    return 0;
}
