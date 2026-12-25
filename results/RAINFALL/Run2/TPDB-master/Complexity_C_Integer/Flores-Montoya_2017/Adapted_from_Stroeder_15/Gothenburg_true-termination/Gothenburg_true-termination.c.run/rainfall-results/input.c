#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int x,int y){
    if (a == b) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = (x > y) ? x : y;
        while (x >= 0 || y >= 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            x = x + a - b - 1;
            y = y + b - a - 1;
            new_rank1 = (x > y) ? x : y;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0 || y >= 0));
        }
    }
    return 0;
}


