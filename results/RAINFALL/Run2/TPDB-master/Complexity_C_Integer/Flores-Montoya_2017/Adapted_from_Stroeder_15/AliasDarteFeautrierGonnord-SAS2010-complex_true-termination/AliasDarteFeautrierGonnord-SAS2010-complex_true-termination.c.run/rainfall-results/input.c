#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = a - b;
    int new_rank2 = 30 - a;
    while (a < 30) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        while (b < a) {
            if (b > 5) {
                b = b + 7;
            } else {
                b = b + 2;
            }
            if (b >= 10 && b <= 12) {
                a = a + 10;
            } else {
                a = a + 1;
            }
        }
        a = a + 2;
        b = b - 10;
        // >>> Infill Update End <<<
        new_rank1 = a - b;
        new_rank2 = 30 - a;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(a < 30));
    }
    return 0;
}
