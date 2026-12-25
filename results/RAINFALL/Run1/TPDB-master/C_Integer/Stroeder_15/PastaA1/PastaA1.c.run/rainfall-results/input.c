#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    
    while (x > 0) {
        y = 0;
// >>> Infill Define <<<
        while (y < x) {
// >>> Infill Update Begin <<<

            y = y+1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
        }
        x = x-1;
    }
    
    return 0;
}
