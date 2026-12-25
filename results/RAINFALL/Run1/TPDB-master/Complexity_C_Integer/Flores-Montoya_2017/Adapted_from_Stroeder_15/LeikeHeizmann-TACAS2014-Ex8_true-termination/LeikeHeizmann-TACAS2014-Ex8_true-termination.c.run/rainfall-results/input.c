#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int q,int y){
    // >>> Infill Define <<<
    while (q > 0) {
        // >>> Infill Update Begin <<<
        if (y > 0) {
            y = 0;
            q = __VERIFIER_nondet_int();
        } else {
            y = y - 1;
            q = q - 1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}