#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int flag,int c,int x,int y){
flag = 1;
c = 0;
// >>> Infill Define <<<
while (flag != 0) {
// >>> Infill Update Begin <<<

        if (x >= y) {
            flag = 0;
        }
        x = x + 1;
        c = c + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}

