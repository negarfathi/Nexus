#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int oldx){
    // >>> Infill Define <<<
    while (x > 0 && x < y && x > 2*oldx) {
        // >>> Infill Update Begin <<<
        oldx = x;
        x = __VERIFIER_nondet_int();
        y = z;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
return 0;
}