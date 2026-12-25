#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int r){
    // >>> Infill Define <<<
    while (i - j >= 1) {
        // >>> Infill Update Begin <<<
        i = i - __VERIFIER_nondet_int();
        r = __VERIFIER_nondet_int() + 1;
        j = j + r;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}