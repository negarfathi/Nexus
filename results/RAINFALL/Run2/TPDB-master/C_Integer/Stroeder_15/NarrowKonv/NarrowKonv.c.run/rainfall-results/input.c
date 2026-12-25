#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int range;
    i = __VERIFIER_nondet_int();
    range = 20;
    
// >>> Infill Define <<<
    while (0 <= i && i <= range) {
// >>> Infill Update Begin <<<

        if (!(0 == i && i == range)) {
            if (i == range) {
                i = 0;
                range = range-1;
            } else {
                i = i+1;
            }
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
