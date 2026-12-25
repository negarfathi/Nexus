#include <stdlib.h>

/*
 * Date: 2013-12-16
 * Author: leike@informatik.uni-freiburg.de
 *
 * Rotates x and y by 90 degrees
 * Does not terminate.
 */

extern int __VERIFIER_nondet_int(void);

int main ()
{
    int oldx;
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (true) {
        // >>> Infill Update Begin <<<
        oldx = x;
        x = -y;
        y = oldx;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}