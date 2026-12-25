#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int j;
    int i;
    int fac;
    j = __VERIFIER_nondet_int();
    i = 1;
    fac = 1;
    
// >>> Infill Define <<<
    while (fac != j) {
// >>> Infill Update Begin <<<

        fac = fac * i;
        i = i+1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
