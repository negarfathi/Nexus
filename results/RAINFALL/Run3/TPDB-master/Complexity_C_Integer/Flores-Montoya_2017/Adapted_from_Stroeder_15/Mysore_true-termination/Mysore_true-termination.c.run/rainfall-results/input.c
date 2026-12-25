#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x){
    if (c >= 2) {
        // >>> Infill Define <<<
        while (x + c >= 0) {
            // >>> Infill Update Begin <<<
            x = x - c;
            c = c + 1;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}