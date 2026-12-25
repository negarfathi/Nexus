#include <stdlib.h>

/*
 * Date: 2014-06-26
 * Author: leike@informatik.uni-freiburg.de
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int c, x;
    x = __VERIFIER_nondet_int();
    c = __VERIFIER_nondet_int();
    if (c == 0) {
        // >>> Infill Define <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            x = x + c;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}