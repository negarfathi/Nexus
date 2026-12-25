#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int oldx,int x,int y){
    // >>> Infill Define <<<
    while (1) {
        // >>> Infill Update Begin <<<
        oldx = x;
        x = -y;
        y = oldx;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}