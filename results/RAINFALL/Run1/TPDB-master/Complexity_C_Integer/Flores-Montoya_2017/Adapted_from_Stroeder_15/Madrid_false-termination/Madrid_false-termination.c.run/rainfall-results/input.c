#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    x = 7;
    // >>> Infill Define <<<
    while (1) {
        // >>> Infill Update Begin <<<
        x = 2;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}