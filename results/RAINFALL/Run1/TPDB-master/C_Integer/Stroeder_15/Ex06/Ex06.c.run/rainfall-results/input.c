#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (i >= -5 && i <= 5) {
// >>> Infill Update Begin <<<

        if (i > 0) {
            i = i-1;
        }
        if (i < 0) {
            i = i+1;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
