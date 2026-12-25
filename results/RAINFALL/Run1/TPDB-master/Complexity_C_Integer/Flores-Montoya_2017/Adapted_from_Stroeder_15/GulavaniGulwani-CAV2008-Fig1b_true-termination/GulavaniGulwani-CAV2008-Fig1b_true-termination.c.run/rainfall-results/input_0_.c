#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int i,int n,int m){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n - x;
    while (x < n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        i = i + 1;
        x = x + 1;
        new_rank1 = n - x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x < n));
    }
    while (x < m) {
        i = i + 1;
        x = x + 1;
    }
    return 0;
}


