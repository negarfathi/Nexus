#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int x,int max){
    if (max > 0) {
        a = 0;
        x = 1;
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = max - x + 1;
        while (x <= max) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            if (__VERIFIER_nondet_int() != 0) {
                a = a + 1;
            } else {
                a = a - 1;
            }
            x = x + 1;
            // >>> Infill Update End <<<
            new_rank1 = max - x + 1;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && new_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x <= max));
        }
    }
    return 0;
}
