#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    while (i != 0) {
        // >>> Infill Update Begin <<<
        if (i > 5) {
            i = i+1;
        } else {
            if (i < -5) {
                i = i-1;
            } else {
                i = 0;
            }
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}