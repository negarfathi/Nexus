#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
// >>> Infill Define <<<
while (x < y) {
// >>> Infill Update Begin <<<

        x = x + 1;
        y = z;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

