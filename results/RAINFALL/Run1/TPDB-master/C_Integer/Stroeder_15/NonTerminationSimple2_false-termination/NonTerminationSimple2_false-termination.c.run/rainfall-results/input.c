#include <stdlib.h>

/*
 * Date: 2013-12-16
 * Author: leike@informatik.uni-freiburg.de
 *
 * Simple example for non-termination
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        x = x + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
