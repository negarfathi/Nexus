#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j;
    int c;
    c = 0;
    i = 0;
// >>> Infill Define <<<
    while (i < 10) {
// >>> Infill Update Begin <<<

        j = 3;
        while (j < 12) {
            j = j - 1;
            c = c + 1;
            j = j + 2;
        }
        i = i + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    return 0;
}
