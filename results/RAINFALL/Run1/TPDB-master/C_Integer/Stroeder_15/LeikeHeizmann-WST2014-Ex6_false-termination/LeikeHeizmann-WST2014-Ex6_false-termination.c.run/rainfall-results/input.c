#include <stdlib.h>

/*
 * Program from Example 6 of
 * 2014WST - Leike, Heizmann - Geometric Series as Nontermination Arguments for Linear Lasso Programs
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int a, b;
    a = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (a >= 1 && b >= 1) {
        // >>> Infill Update Begin <<<
        a = 2*a;
        b = 3*b;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
