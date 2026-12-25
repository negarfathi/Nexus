#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
if (y >= 5) {
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        y = y - 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
}
return 0;
}