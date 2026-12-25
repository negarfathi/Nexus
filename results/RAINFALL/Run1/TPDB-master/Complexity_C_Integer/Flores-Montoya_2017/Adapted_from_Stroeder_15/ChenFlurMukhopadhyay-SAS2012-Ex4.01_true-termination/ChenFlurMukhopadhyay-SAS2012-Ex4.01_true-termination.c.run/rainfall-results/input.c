#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int n){
// >>> Infill Define <<<
while (x + y >= 0 && x <= n) {
// >>> Infill Update Begin <<<

        x = 2*x + y;
        y = z;
        z = z;
        z = z + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

