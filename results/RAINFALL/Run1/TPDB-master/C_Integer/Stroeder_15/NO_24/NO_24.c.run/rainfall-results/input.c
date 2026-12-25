#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int a;
    int b;
    a = 1;
    b = 2;
    
// >>> Infill Define <<<
    while (a + b < 5) {
// >>> Infill Update Begin <<<

        a = a - b;
        b = a + b;
        a = b - a;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
