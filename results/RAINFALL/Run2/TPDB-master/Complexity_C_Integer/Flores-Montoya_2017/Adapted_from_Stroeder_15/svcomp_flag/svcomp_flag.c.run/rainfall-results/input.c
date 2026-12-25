#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int flag,int c,int x,int y){
    flag = 1;
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y - x + 1;
    int new_rank2 = 0;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if (x >= y) {
        flag = 0;
    }
    x = x + 1;
    c = c + 1;
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert((new_rank1 >= 0) || !(flag != 0));
    return 0;
}
