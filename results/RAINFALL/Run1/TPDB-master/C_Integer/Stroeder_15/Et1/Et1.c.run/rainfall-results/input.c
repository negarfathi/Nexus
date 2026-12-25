#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int a;
    int b;
    a = - __VERIFIER_nondet_int();
    b = - __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (a > b) {
// >>> Infill Update Begin <<<

        b = b + a;
        a = a + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
