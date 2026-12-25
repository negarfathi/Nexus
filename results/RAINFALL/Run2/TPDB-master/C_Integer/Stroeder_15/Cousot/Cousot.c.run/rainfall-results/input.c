#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (true) {
// >>> Infill Update Begin <<<

        if (i < j) {
            i = i+4;
        } else {
            j = j+1;
            i = i+2;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
