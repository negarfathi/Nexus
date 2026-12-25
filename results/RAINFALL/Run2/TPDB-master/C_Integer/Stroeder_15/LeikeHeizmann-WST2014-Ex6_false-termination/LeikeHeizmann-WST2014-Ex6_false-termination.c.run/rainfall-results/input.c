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
    int old_rank1;
    int new_rank1 = a + b;
    while (a >= 1 && b >= 1) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        a = 2*a;
        b = 3*b;
        new_rank1 = a + b;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(a >= 1 && b >= 1));
    }
    return 0;
}


