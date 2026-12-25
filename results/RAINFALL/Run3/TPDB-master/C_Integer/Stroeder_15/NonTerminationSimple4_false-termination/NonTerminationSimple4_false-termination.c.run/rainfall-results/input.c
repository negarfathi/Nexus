#include <stdlib.h>

/*
 * Date: 2014-06-26
 * Author: leike@informatik.uni-freiburg.de
 *
 * Does not terminate for y >= 5.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (y >= 5) {
        // >>> Infill Define <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            y = y - 1;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
