#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int n,int b){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (b == 1) ? x : (n - y);
    int new_rank2 = (b == 1) ? y : 0;
    while (x >= 0 && 0 <= y && y <= n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (b == 0) {
            y = y + 1;
            if (__VERIFIER_nondet_int() != 0) {
                b = 1;
            }
        } else {
            y = y - 1;
            if (__VERIFIER_nondet_int() != 0) {
                x = x - 1;
                b = 0;
            }
        }
        // >>> Infill Update End <<<
        new_rank1 = (b == 1) ? x : (n - y);
        new_rank2 = (b == 1) ? y : 0;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0 && 0 <= y && y <= n));
    }
    return 0;
}
