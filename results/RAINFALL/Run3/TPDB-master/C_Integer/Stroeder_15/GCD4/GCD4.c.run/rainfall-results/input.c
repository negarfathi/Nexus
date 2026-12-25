#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int tmp;
    int xtmp;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while(y > 0 && x > 0) {
// >>> Infill Update Begin <<<

        tmp = y;
        xtmp = x;
        
        while(xtmp>=y && y > 0) {
            xtmp = xtmp - y;
        }
        
        y = xtmp;
        x = tmp;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
