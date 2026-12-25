#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    x = 1;
    y = 1;
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        x = 2*x;
        y = 3*y;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}