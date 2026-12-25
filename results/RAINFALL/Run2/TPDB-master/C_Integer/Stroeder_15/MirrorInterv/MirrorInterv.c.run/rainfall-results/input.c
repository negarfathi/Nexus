#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int range;
    i = __VERIFIER_nondet_int();
    range = 20;
    
// >>> Infill Define <<<
    while (-range <= i && i <= range) {
// >>> Infill Update Begin <<<

        if (range-i < 5 || range+i < 5) {
            i = i*(-1);
        } else {
            range = range+1;
            i = i-1;
            if (i == 0) {
                range = -1;
            }
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
