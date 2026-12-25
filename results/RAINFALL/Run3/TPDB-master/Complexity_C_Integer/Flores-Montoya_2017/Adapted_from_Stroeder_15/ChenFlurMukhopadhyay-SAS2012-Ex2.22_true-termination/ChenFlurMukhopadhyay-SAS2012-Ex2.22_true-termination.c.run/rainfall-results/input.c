#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldy){
// >>> Infill Define <<<
while (x > 0 && y <= -oldy) {
// >>> Infill Update Begin <<<

        x = y;
        oldy = y;
        y = __VERIFIER_nondet_int();
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

