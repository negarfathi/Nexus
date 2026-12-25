#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int q,int olda){
    // >>> Infill Define <<<
    while (q > 0) {
        // >>> Infill Update Begin <<<
        q = q + a - 1;
        olda = a;
        a = 3*olda - 4*b;
        b = 4*olda + 3*b;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
