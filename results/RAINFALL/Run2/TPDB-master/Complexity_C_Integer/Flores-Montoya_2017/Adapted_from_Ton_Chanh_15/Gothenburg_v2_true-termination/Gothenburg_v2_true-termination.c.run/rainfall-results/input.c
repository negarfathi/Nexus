#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int a,int b){
    if (a == b + 1 && x < 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = y;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x = x + a - b - 1;
        y = y + b - a - 1;
        new_rank1 = y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0 || y >= 0));
    }
    return 0;
}
