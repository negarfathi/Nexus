#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int olda){
    // >>> Infill Define <<<
    while (a >= 7) {
        // >>> Infill Update Begin <<<
        olda = a;
        a = b;
        b = olda + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}