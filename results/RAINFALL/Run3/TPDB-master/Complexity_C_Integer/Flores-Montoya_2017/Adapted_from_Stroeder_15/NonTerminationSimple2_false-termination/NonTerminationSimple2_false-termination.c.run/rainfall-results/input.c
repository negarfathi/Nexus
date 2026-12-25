#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        x = x + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}