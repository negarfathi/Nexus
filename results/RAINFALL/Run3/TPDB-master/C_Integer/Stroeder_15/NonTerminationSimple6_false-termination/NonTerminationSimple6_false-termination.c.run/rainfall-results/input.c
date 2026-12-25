#include <stdlib.h>

/*
 * Date: 2014-06-26
 * Author: leike@informatik.uni-freiburg.de
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int c, x;
    c = 5;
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
