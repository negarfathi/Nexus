#include <stdlib.h>

/*
 * Date: 2014-06-26
 * Author: leike@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x > 1) {
        // >>> Infill Update Begin <<<
    
        x = 2*x;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
