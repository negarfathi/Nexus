#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    i = 0;
    // >>> Infill Define <<<
    while (i < 100) {
        // >>> Infill Update Begin <<<
        i = i+1;
        i = i-1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}