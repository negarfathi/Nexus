#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int w;
    i = __VERIFIER_nondet_int();
    w = 5;
    
// >>> Infill Define <<<
    while (i != 0) {
// >>> Infill Update Begin <<<

        if (i < -w) {
            i = i-1;
            i = i*(-1);
        } else {
            if (i > w) {
                i = i+1;
                i = i*(-1);
            } else {
                i = 0;
            }
        }
        w = w+1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }

    return 0;
}
