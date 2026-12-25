#include <stdlib.h>

/*
 * Program from Fig.1b of
 * 2008CAV - Gulavani,Gulwani - A Numerical Abstract Domain Based on Expression Abstraction and Max Operator with Application in Timing Analysis
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, i, n, m;
	x = __VERIFIER_nondet_int();
	i = __VERIFIER_nondet_int();
	n = __VERIFIER_nondet_int();
	m = __VERIFIER_nondet_int();
// >>> Infill Define <<<
	while (x < n) {
// >>> Infill Update Begin <<<

		i = i + 1;
		x = x + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
	while (x < m) {
		i = i + 1;
		x = x + 1;
	}
	return 0;
}
