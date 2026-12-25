#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx){
    // >>> Infill Define <<<
    while (x < 5) {
        // >>> Infill Update Begin <<<
        oldx = x;
        x = oldx - y;
        y = oldx + y;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}