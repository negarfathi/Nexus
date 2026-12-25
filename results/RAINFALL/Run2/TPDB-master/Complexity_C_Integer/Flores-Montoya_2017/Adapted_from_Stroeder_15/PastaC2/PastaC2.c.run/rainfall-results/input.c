#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
while (x >= 0) {
        x = x+1;
        y = 1;
// >>> Infill Define <<<
        while (x >= y) {
// >>> Infill Update Begin <<<

            y = y+1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
        }
        x = x-2;
    }
return 0;
}

