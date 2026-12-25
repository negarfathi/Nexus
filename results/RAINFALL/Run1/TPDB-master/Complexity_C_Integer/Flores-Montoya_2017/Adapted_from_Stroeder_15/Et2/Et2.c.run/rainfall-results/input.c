#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int r){
    // >>> Infill Define <<<
    while (b > 0) {
        // >>> Infill Update Begin <<<
        r =  __VERIFIER_nondet_int();
        b = a - 1 - r;
        a = a - 1 - r;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}