#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res,int min){
res = 0;
if (x < y) { min = x; }
    else { min = y; }
// >>> Infill Define <<<
while (min == y) {
// >>> Infill Update Begin <<<

        y = y+1;
        res = res+1;
        if (x < y) { min = x; }
        else { min = y; }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

