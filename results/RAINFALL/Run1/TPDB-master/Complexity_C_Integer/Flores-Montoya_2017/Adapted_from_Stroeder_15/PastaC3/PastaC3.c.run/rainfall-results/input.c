#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
// >>> Infill Define <<<
while (x < y) {
// >>> Infill Update Begin <<<

        if (x < z) {
            x = x+1;
        } else {
            z = z+1;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

