#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int up;
    i = __VERIFIER_nondet_int();
    up = 0;
    
// >>> Infill Define <<<
    while (0 <= i && i <= 10) {
// >>> Infill Update Begin <<<

        if (i >= 10) {
            up = 0;
        }
        if (i <= 0) {
            up = 1;
        }
        if (up >= 1) {
            i = i+1;
        } else {
            i = i-1;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
