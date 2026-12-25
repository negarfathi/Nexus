#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (i != 0) {
// >>> Infill Update Begin <<<

        if (i > 5) {
            i = i+1;
        } else {
            if (i < -5) {
                i = i-1;
            } else {
                i = 0;
            }
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }

    return 0;
}
