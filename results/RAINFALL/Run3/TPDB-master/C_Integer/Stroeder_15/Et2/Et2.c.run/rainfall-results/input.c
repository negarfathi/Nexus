#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int a;
    int b;
    int r;
    a = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (b > 0) {
// >>> Infill Update Begin <<<

        r =  __VERIFIER_nondet_int();
        b = a - 1 - r;
        a = a - 1 - r;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
