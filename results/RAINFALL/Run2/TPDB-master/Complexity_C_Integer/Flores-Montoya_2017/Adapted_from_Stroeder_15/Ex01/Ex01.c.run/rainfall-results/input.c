#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    while (i < 0) {
        // >>> Infill Update Begin <<<
        i = i-1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
