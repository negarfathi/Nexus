#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    // >>> Infill Define <<<
    while ( x >= 0 ) {
        // >>> Infill Update Begin <<<
        x = -2*x + 10;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}