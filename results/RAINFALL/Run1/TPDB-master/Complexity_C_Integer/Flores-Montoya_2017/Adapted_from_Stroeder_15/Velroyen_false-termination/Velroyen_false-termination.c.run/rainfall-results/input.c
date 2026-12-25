#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    // >>> Infill Define <<<
    while (x!=0) {
        // >>> Infill Update Begin <<<
        if (-5 <= x && x <= 35) {
            if (x < 0) {
                x = -5;
            } else {
                if (x > 30) {
                    x = 35;
                } else {
                    x = x - 1;
                }
            }
        } else {
            x = 0;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
