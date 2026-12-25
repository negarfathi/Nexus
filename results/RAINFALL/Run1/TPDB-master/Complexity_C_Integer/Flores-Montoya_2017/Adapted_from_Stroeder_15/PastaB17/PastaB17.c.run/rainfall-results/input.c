#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
// >>> Infill Define <<<
while (x > z) {
// >>> Infill Update Begin <<<

        while (y > z) {
            y = y-1;
        }
        x = x-1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

