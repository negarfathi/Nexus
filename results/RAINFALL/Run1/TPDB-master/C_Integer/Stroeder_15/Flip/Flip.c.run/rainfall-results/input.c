#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    int t;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    t = 0;
    
// >>> Infill Define <<<
    while (i != 0 && j != 0) {
// >>> Infill Update Begin <<<

        t = i;
        i = j;
        j = t;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
