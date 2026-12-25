#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int n,int sum){
sum = 0;
// >>> Infill Define <<<
while (n != 0) {
// >>> Infill Update Begin <<<

        sum = sum + n;
        n = n - 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}