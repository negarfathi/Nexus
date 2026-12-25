#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    while (1) {
        // >>> Infill Update Begin <<<
        if (i > 0) {
            i = i-1;
        }
        if (i < 0) {
            i = i+1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}