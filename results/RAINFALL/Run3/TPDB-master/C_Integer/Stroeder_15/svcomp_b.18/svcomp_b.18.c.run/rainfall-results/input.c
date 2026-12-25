#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
// >>> Infill Define <<<
    while ((x > 0) && (y > 0)) {
// >>> Infill Update Begin <<<

        if (x > y) {
            while (x > 0) {
                x = x - 1;
            }
        } else {
            while (y > 0) {
                y = y - 1;
            }
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    return 0;
}
