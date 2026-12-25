#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x){
    if (c == 0) {
        // >>> Infill Define <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            x = x + c;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
