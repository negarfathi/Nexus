#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int k,int i,int j,int n){
    if (k >= 1) {
        i = 0;
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = n - i;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        while (i < n) {
            j = 0;
            while (j <= i) {
                j = j + k;
            }
            i = i + 1;
            // >>> Infill Update End <<<
            new_rank1 = n - i;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(i < n));
        }
    }
    return 0;
}
