#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int tx,int y,int ty,int n){
    if (x + y >= 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = n - (2*tx + y);
        // >>> Infill Update Begin <<<
        while (x <= n && x >= 2 * tx + y && y >= ty + 1 && x >= tx + 1) {
            old_rank1 = new_rank1;
            if (__VERIFIER_nondet_int() != 0) {
                tx = x;
                ty = y;
                x = __VERIFIER_nondet_int();
                y = __VERIFIER_nondet_int();
            } else {
                tx = x;
                x = __VERIFIER_nondet_int();
            }
            // >>> Infill Update End <<<
            new_rank1 = n - (2*tx + y);
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x <= n && x >= 2 * tx + y && y >= ty + 1 && x >= tx + 1));
        }
    }
    return 0;
}


