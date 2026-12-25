#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x1,int x2){
// >>> Infill Define <<<
while (x1 <= 10) {
// >>> Infill Update Begin <<<

        x2 = 1000;
        while (x2 > 1) {
            x2 = x2 -1;
        }
        x1 = x1 + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

