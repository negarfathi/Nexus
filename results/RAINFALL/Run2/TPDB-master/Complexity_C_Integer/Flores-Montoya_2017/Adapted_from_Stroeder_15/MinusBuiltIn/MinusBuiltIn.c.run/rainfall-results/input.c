#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res){
    res = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x - y;
    while (x > y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        y = x+1;
        res = res+1;
        new_rank1 = x - y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y));
    }
    return 0;
}


