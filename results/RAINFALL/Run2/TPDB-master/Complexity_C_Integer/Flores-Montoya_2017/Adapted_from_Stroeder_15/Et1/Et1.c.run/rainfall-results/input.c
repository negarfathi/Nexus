#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    a = - __VERIFIER_nondet_int();
    b = - __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = a - b;
    while (a > b) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        b = b + a;
        a = a + 1;
        new_rank1 = a - b;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(a > b));
    }
    return 0;
}


