#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
if (x <= 10000 && x >= -10000 && y <= 10000 && z <= 10000) {
    // >>> Infill Define <<<
    while (y >= 1) {
        // >>> Infill Update Begin <<<
        x = x - 1;
        while (y < z) {
            x = x + 1;
            z = z - 1;
        }
        y = x + y;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
}
return 0;
}