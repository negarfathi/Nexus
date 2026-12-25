#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int c, x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    c = 0;
// >>> Infill Define <<<
    while (x < y) {
// >>> Infill Update Begin <<<

        if (x < z) {
            x = x + 1;
        } else {
            z = z + 1;
        }
        c = c + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    return 0;
}


