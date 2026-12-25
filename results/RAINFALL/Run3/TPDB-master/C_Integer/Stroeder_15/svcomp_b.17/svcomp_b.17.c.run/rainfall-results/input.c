#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    c = 0;
    while (x > z) {
// >>> Infill Define <<<
        while (y > z) {
// >>> Infill Update Begin <<<

            y = y - 1;
            c = c + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
        }
        c = c + 1;
        x = x - 1;
    }
    return 0;
}
