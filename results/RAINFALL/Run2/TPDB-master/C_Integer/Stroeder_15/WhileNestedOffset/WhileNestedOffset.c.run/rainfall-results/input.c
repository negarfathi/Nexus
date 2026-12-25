#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (i < 10) {
// >>> Infill Update Begin <<<

        j = i;
        while (j > 5) {
            j = j+1;
        }
        i = i+1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}