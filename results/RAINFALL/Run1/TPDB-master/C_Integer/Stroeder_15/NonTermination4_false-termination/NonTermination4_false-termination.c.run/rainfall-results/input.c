#include <stdlib.h>

/*
 * Date: 2013-12-20
 * Author: leike@informatik.uni-freiburg.de
 *
 * Difficult example for non-termination
 *
 * y = x^log_2(3)
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y;
    x = 1;
    y = 1;
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        x = 2*x;
        y = 3*y;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
