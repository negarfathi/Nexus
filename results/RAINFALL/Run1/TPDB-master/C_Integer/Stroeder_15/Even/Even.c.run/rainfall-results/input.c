#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int b;
    i = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (i != 1 && i != 0) {
// >>> Infill Update Begin <<<

        i = i-2;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
