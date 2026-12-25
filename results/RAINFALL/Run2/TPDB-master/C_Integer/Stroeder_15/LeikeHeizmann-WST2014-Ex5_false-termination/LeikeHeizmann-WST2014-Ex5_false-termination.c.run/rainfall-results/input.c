#include <stdlib.h>

/*
 * Program from Example 5 of
 * 2014WST - Leike, Heizmann - Geometric Series as Nontermination Arguments for Linear Lasso Programs
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int a, b, olda;
    a = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (a >= 7) {
        // >>> Infill Update Begin <<<
        olda = a;
        a = b;
        b = olda + 1;
        // b = a + 1; is a typo in the paper
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
