#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx){
    // >>> Infill Define <<<
    while (4*x - 5*y > 0) {
        // >>> Infill Update Begin <<<
        oldx = x;
        x = 2*oldx + 4*y;
        y = 4*oldx;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
return 0;
}
