#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    if (x > 0) {
        // >>> Infill Define <<<
        while (x != 0) {
            // >>> Infill Update Begin <<<
            x = x - 2;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}