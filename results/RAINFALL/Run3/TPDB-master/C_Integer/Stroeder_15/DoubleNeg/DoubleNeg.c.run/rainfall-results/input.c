#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (i*j > 0) {
// >>> Infill Update Begin <<<

        i = i - 1;
        j = j - 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
