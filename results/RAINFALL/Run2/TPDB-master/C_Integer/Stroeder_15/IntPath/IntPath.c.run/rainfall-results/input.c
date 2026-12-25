#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int x;
    int y;
    i = __VERIFIER_nondet_int();
    x = 0;
    y = 0;
    
    if (i > 10) {
        x = 1;
    } else {
        y = 1;
    }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
// >>> Infill Define <<<
    while (x == y) { }
// >>> Infill Update Begin <<<

    
    return 0;
}
