#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int n,int sum){
    sum = 0;
    // >>> Infill Define <<<
    if (n <= 0) return 0;
    int old_rank1, new_rank1 = n;
    // >>> Infill Update Begin <<<
    while (n != 0) {
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        sum = sum + n;
        n = n - 1;
        new_rank1 = n;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(n != 0));
    }
    return 0;
}
