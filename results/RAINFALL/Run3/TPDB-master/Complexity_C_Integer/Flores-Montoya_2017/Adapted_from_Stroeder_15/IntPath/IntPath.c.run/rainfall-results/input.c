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
    int old_rank1, new_rank1;
    new_rank1 = 0;
    old_rank1 = new_rank1 + 1;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x == y));
    // >>> Infill Define <<<
    while (x == y) { }
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    return 0;
}