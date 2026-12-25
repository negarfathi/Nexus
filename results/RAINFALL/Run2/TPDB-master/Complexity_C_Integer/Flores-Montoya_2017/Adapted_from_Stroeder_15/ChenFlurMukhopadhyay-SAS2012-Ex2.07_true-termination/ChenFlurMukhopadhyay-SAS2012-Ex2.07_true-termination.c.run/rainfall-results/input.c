#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
// >>> Infill Define <<<
while (x > 0 && x < y) {
// >>> Infill Update Begin <<<

        x = 2*x;
        y = y + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

