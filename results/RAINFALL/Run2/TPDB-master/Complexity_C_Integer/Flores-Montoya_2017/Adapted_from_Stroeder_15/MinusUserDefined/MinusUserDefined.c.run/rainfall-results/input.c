#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res){
res = 0;
while (x > 0 && y > 0) {
        x = x-1;
        y = y-1;
    }
// >>> Infill Define <<<
while (x > 0) {
// >>> Infill Update Begin <<<

        y = y+1;
        res = res+1;
        while (x > 0 && y > 0) {
            x = x-1;
            y = y-1;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

