#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (i < 10) {
// >>> Infill Update Begin <<<

        if (i != 3) {
            i = i+1;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
