#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int n;
    int i;
    int j;
    int t;
    n = __VERIFIER_nondet_int();
    i = 0;
    j = 1;
    t = 0;
    
// >>> Infill Define <<<
    while (j != n) {
// >>> Infill Update Begin <<<

        t = j+i;
        i = j;
        j = t;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
