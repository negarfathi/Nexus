#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    // >>> Infill Define <<<
    while (x > 1) {
        // >>> Infill Update Begin <<<
        x = 2*x;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}