#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    // >>> Infill Define <<<
    while (a >= 1 && b >= 1) {
        // >>> Infill Update Begin <<<
        a = 2*a;
        b = 3*b;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}