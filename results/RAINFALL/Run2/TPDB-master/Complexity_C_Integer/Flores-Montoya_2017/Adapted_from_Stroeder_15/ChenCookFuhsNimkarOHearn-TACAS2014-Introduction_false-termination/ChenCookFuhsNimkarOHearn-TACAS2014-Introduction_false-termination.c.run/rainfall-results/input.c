#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int k,int i){
    if (k >= 0) {
        
    } else {
        i = -1;
    }
    // >>> Infill Define <<<
    while (i >= 0) {
        // >>> Infill Update Begin <<<
        i = __VERIFIER_nondet_int();
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    i = 2;
    return 0;
}