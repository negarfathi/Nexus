#include <stdlib.h>

/*
 * Date: 2013-12-16
 * Author: leike@informatik.uni-freiburg.de
 *
 * Does not terminate for c >= 0.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int c, x;
    c = __VERIFIER_nondet_int();
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        x = x + c;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
