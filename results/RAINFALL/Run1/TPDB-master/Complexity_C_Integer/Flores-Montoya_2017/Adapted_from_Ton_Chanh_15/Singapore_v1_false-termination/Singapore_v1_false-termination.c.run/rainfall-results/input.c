#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (x + y > 0) {
        // >>> Infill Define <<<
        while (x > 0) {
            // >>> Infill Update Begin <<<
            x = x + x + y;
            y = y - 1;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}