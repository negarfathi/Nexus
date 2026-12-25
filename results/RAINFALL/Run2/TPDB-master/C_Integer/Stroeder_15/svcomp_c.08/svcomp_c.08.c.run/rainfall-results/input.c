#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int c, i, j;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    c = 0;
    while (i >= 0) {
        j = 0;
// >>> Infill Define <<<
        while (j <= i - 1) {
// >>> Infill Update Begin <<<

            j = j + 1;
            c = c + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
        }
        i = i - 1;
    }
    return 0;
}
