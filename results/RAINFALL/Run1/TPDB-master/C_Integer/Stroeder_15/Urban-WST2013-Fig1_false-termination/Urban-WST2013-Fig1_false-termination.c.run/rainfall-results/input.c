#include <stdlib.h>

/*
 * Program from Fig.2 of
 * 2013WST - Urban - Piecewise-Defined Ranking Functions
 *
 * Date: 12.12.2012
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x <= 10) {
        // >>> Infill Update Begin <<<
        if (x > 6) {
            x = x + 2;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
