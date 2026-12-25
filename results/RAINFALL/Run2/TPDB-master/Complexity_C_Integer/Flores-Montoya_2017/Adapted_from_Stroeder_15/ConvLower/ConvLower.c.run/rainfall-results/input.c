#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    while (i > 5) {
        // >>> Infill Update Begin <<<
        if (i != 10) {
            i = i-1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}