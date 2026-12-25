#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    while (x > 0) {
        // >>> Infill Update Begin <<<
        x = x + y;
        y = -2*y;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}