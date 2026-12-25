#include <stdlib.h>

/*
 * Program from the example depicted in the introduction of
 * 2014TACAS - Chen,Cook,Fuhs,Nimkar,O’Hearn - Proving Nontermination via Safety
 *
 * Date: 2014-06-28
 * Author: Matthias Heizmann
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int k, i;
    k = __VERIFIER_nondet_int();
    i = __VERIFIER_nondet_int();
    if (k >= 0) {
        // skip
    } else {
        i = -1;
    }
    // >>> Infill Define <<<
    while (i >= 0) {
        // >>> Infill Update Begin <<<
        i = __VERIFIER_nondet_int();
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    i = 2;
    return 0;
}
