#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = 0;
    
// >>> Infill Define <<<
    while (i < 100) {
// >>> Infill Update Begin <<<

        if (i < 50) { i = 51; }
        else { i = 49; }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
