#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int t){
t = 0;
// >>> Infill Define <<<
while (i != 0 && j != 0) {
// >>> Infill Update Begin <<<

        t = i;
        i = j;
        j = t;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}
