#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    int old_rank2, new_rank2;
    new_rank1 = x;
    new_rank2 = x - y;
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = x - y;
        // >>> Infill Update End <<<
        x = x+1;
        y = 1;
        while (x >= y) {
            y = y+1;
        }
        new_rank2 = x - y;
        x = x-2;
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0);
        //@ assert((new_rank1 >= 0) || !(x >= 0));
        //@ assert((old_rank2 > new_rank2) && old_rank2 >= 0);
        //@ assert((new_rank2 >= 0) || !(x >= y));
    }
return 0;
}