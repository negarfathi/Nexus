#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    // >>> Infill Define <<<
    while (x <= 10) {
        // >>> Infill Update Begin <<<
        if (x > 6) {
            x = x + 2;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}