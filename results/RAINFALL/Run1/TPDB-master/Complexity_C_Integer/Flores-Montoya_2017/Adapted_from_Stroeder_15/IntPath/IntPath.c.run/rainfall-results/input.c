#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int x,int y){
    x = 0;
    y = 0;
    if (i > 10) {
        x = 1;
    } else {
        y = 1;
    }
    // >>> Infill Update End <<<
    int old_rank1, old_rank2, new_rank1 = 0, new_rank2 = 0;
    new_rank1 = x;
    new_rank2 = y;
    // >>> Infill Assert <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    //@ assert(old_rank1 > new_rank1 || !(x==y));
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x==y));
    // >>> Infill Define <<<
    // (declarations already done)
    while (x == y) { }
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    new_rank1 = x;
    new_rank2 = y;
    return 0;
}
