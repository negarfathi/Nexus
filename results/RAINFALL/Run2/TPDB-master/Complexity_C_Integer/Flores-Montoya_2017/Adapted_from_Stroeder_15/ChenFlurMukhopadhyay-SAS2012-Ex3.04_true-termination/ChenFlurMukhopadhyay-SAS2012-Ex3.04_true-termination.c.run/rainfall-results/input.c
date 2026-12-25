#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    while (x + y >= 0 && x <= z) {
        // >>> Infill Update Begin <<<
        x = 2*x + y;
        y = y + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}