#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = 3;

// >>> Infill Define <<<
    while (i >= 3) {
// >>> Infill Update Begin <<<

        if (i > 5) {
            i = i+3;
        } else {
            if (i > 10) {
                i = i-2;
            } else {
                i = i+1;
            }
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }

    return 0;
}
