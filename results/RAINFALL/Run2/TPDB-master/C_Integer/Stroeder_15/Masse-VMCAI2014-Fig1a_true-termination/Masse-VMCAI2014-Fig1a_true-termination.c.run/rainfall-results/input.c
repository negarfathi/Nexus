#include <stdlib.h>

/*
 * Program from Fig.1a of
 * 2014VMCAI - Massé - Policy Iteration-Based Conditional Termination and Ranking Functions
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int a, b;
	a = __VERIFIER_nondet_int();
	b = __VERIFIER_nondet_int();
// >>> Infill Define <<<
	while (a >= 0) {
// >>> Infill Update Begin <<<

		a = a + b;
		if (b >= 0) {
			b = -b - 1;
		} else {
			b = -b;
		}
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
	return 0;
}
